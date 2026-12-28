/*
	Program: dOS-CLI; Module: Kernel; File: pci.c
	Copyright (C) 2026  DustAtom  <DustAtom.dev@proton.me>

	dOS-CLI is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, either version 3 of the License, or
	(at your option) any later version.

	dOS-CLI is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

/*
 * PCI bus driver.
 */

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include <sys/pci.h>

#include <Kernel/pci.h>
#include <Kernel/ports.h>

#define PCI_ADDRESS_PORT 0x0CF8
#define PCI_DATA_PORT    0x0CFC

#define PCI_BUS_MAX      256
#define PCI_DEVICE_MAX   32
#define PCI_FUNCTION_MAX 8

/* Configuration space offsets. */
#define PCI_CONFIG_VENDOR        0x00
#define PCI_CONFIG_DEVICE        0x02
#define PCI_CONFIG_REVISION      0x08
#define PCI_CONFIG_CLASS         0x0A  // subclass, then base class
#define PCI_CONFIG_HEADER        0x0E
#define PCI_CONFIG_BAR           0x10
#define PCI_CONFIG_SECONDARY_BUS 0x19
#define PCI_CONFIG_SUBSYSTEM     0x2C
#define PCI_CONFIG_IRQ_LINE      0x3C
#define PCI_CONFIG_IRQ_PIN       0x3D

#define PCI_HEADER_TYPE_MASK 0x7F

/* Base address register flag bits. */
#define PCI_BAR_SPACE_IO     0x01u
#define PCI_BAR_MEM_TYPE     0x06u  // bits 2:1
#define PCI_BAR_MEM_TYPE_24  0x02u
#define PCI_BAR_MEM_TYPE_64  0x04u
#define PCI_BAR_MEM_PREFETCH 0x08u
#define PCI_BAR_IO_FLAGS     0x03u
#define PCI_BAR_MEM_FLAGS    0x0Fu

static struct pci_device_t devices[PCI_MAX_DEVICES];
static size_t device_count;
static bool bus_visited[PCI_BUS_MAX];

static void pci_select(
	uint8_t bus,
	uint8_t device,
	uint8_t function,
	uint8_t offset
) {
	// Derived from https://wiki.osdev.org/PCI
	// (and other functions but I forgot I think)

	const uint32_t address = 0x80000000u
		| ((uint32_t)bus << 16)
		| ((uint32_t)device << 11)
		| ((uint32_t)function << 8)
		| (uint32_t)(offset & 0xFCu);

	outl(PCI_ADDRESS_PORT, address);
}

static uint32_t pci_read32(
	uint8_t bus,
	uint8_t device,
	uint8_t function,
	uint8_t offset
) {
	pci_select(bus, device, function, offset);
	return inl(PCI_DATA_PORT);
}

static uint16_t pci_read16(
	uint8_t bus,
	uint8_t device,
	uint8_t function,
	uint8_t offset
) {
	const uint32_t value = pci_read32(bus, device, function, offset);
	return (uint16_t)(value >> ((offset & 3u) * 8u));
}

static uint8_t pci_read8(
	uint8_t bus,
	uint8_t device,
	uint8_t function,
	uint8_t offset
) {
	const uint32_t value = pci_read32(bus, device, function, offset);
	return (uint8_t)(value >> ((offset & 3u) * 8u));
}

static void pci_write32(
	uint8_t bus,
	uint8_t device,
	uint8_t function,
	uint8_t offset,
	uint32_t value
) {
	pci_select(bus, device, function, offset);
	outl(PCI_DATA_PORT, value);
}

static bool pci_function_present(
	uint8_t bus,
	uint8_t device,
	uint8_t function
) {
	return pci_read16(bus, device, function, PCI_CONFIG_VENDOR) != 0xFFFFu;
}

static uint32_t pci_mask_test(
	uint8_t bus,
	uint8_t device,
	uint8_t function,
	uint8_t offset
) {
	const uint32_t saved = pci_read32(bus, device, function, offset);

	// Fill with 0b111111111...
	pci_write32(bus, device, function, offset, 0xFFFFFFFFu);
	const uint32_t masked = pci_read32(bus, device, function, offset);

	pci_write32(bus, device, function, offset, saved);

	// Mask size
	return masked;
}

static uint32_t pci_bar_size(
	uint8_t bus,
	uint8_t device,
	uint8_t function,
	uint8_t index,
	bool io
) {
	const uint8_t offset = (uint8_t)(PCI_CONFIG_BAR + index * 4u);
	const uint32_t flags = io ? PCI_BAR_IO_FLAGS : PCI_BAR_MEM_FLAGS;
	const uint32_t low = pci_mask_test(bus, device, function, offset);

	if (!io && (low & PCI_BAR_MEM_TYPE) == PCI_BAR_MEM_TYPE_64) {
		// 64-bit BAR sizes

		const uint64_t mask = (uint64_t)(low & ~flags)
			| ((uint64_t)pci_mask_test(
				bus,
				device,
				function,
				(uint8_t)(offset + 4u)
			) << 32);

		const uint64_t size = (~mask) + 1u;
		if (size > 0xFFFFFFFFull) {
			// Does not fit in 32 bits
			return 0;
		}

		return (uint32_t)size;
	}

	if (low == 0xFFFFFFFFu) {
		// BAR with no size
		return 0;
	}

	return (~(low & ~flags)) + 1u;
}

static void pci_decode_bar(
	uint8_t bus,
	uint8_t device,
	uint8_t function,
	uint8_t index,
	struct pci_bar_t* bar
) {
	const uint32_t value = pci_read32(
		bus,
		device,
		function,
		(uint8_t)(PCI_CONFIG_BAR + index * 4u)
	);

	if ((value & PCI_BAR_SPACE_IO) != 0) {
		bar->type = PCI_BAR_IO;
		bar->prefetchable = false;
		bar->base = value & ~PCI_BAR_IO_FLAGS;
		bar->size = pci_bar_size(bus, device, function, index, true);
		return;
	}

	bar->base = value & ~PCI_BAR_MEM_FLAGS;
	bar->prefetchable = (value & PCI_BAR_MEM_PREFETCH) != 0;

	switch (value & PCI_BAR_MEM_TYPE) {
		case PCI_BAR_MEM_TYPE_64:
			bar->type = PCI_BAR_MEM64;
			break;
		case PCI_BAR_MEM_TYPE_24:
			bar->type = PCI_BAR_MEM24;
			break;
		default:
			bar->type = PCI_BAR_MEM32;
			break;
	}

	bar->size = pci_bar_size(bus, device, function, index, false);
}

static void pci_decode_bars(
	uint8_t bus,
	uint8_t device,
	uint8_t function,
	struct pci_device_t* out
) {
	for (uint8_t index = 0; index < PCI_BAR_MAX; index++) {
		const uint32_t value = pci_read32(
			bus,
			device,
			function,
			(uint8_t)(PCI_CONFIG_BAR + index * 4u)
		);

		if (value == 0) {
			continue;
		}

		pci_decode_bar(bus, device, function, index, &out->bar[index]);

		// A 64-bit register uses the following slot as its upper half
		if (out->bar[index].type == PCI_BAR_MEM64) {
			index++;
		}
	}
}

static void pci_decode(
	uint8_t bus,
	uint8_t device,
	uint8_t function,
	struct pci_device_t* out
) {
	*out = (struct pci_device_t){ 0 };  // peak syntax

	const uint16_t class = pci_read16(bus, device, function, PCI_CONFIG_CLASS);

	out->bus         = bus;
	out->device      = device;
	out->function    = function;
	out->vendor      = pci_read16(bus, device, function, PCI_CONFIG_VENDOR);
	out->device_id   = pci_read16(bus, device, function, PCI_CONFIG_DEVICE);
	out->revision    = pci_read8(bus, device, function, PCI_CONFIG_REVISION);
	out->subclass    = (uint8_t)(class & 0xFFu);
	out->base_class  = (uint8_t)(class >> 8);
	out->header_type = pci_read8(bus, device, function, PCI_CONFIG_HEADER);

	if ((out->header_type & PCI_HEADER_TYPE_MASK) != PCI_HEADER_DEVICE) {
		return;
	}

	out->irq_line = pci_read8(bus, device, function, PCI_CONFIG_IRQ_LINE);
	out->irq_pin  = pci_read8(bus, device, function, PCI_CONFIG_IRQ_PIN);

	out->subsystem_vendor = pci_read16(bus, device, function, PCI_CONFIG_SUBSYSTEM);
	out->subsystem_id = pci_read16(
		bus,
		device,
		function,
		(uint8_t)(PCI_CONFIG_SUBSYSTEM + 2u)
	);

	pci_decode_bars(bus, device, function, out);
}

static void pci_scan_bus(uint8_t bus) {
	if (bus_visited[bus]) {
		// Avoid going in circles
		return;
	}
	bus_visited[bus] = true;

	for (uint8_t device = 0; device < PCI_DEVICE_MAX; device++) {
		if (!pci_function_present(bus, device, 0)) {
			continue;
		}

		const uint8_t header = pci_read8(bus, device, 0, PCI_CONFIG_HEADER);

		for (uint8_t function = 0; function < PCI_FUNCTION_MAX; function++) {
			if (!pci_function_present(bus, device, function)) {
				continue;
			}
			if (device_count < PCI_MAX_DEVICES) {
				pci_decode(bus, device, function, &devices[device_count]);
				device_count++;
			}
		}

		if ((header & PCI_HEADER_TYPE_MASK) == PCI_HEADER_PCI_BRIDGE) {
			pci_scan_bus(pci_read8(bus, device, 0, PCI_CONFIG_SECONDARY_BUS));
		}
	}
}

void pci_scan(void) {
	device_count = 0;

	for (size_t bus = 0; bus < PCI_BUS_MAX; bus++) {
		bus_visited[bus] = false;
	}

	pci_scan_bus(0);
}

size_t pci_device_count(void) {
	return device_count;
}

const struct pci_device_t* pci_device_at(size_t index) {
	if (index >= device_count) {
		return NULL;
	}

	return &devices[index];
}
