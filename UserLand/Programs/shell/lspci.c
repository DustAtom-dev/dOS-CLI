/*
	Program: dOS-CLI; Module: Userland; Program: shell; File: lspci.c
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
 * Reports the PCI functions the kernel enumerated.
 * `-V` is verbose.
 * Any other argument shows usage.
 */

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include <sys/pci.h>

#include "shell.h"

/* Some class names for easier reading. */

struct pci_class_name_t {
	uint8_t base;
	uint8_t subclass;
	const char* name;
};

static const struct pci_class_name_t pci_subclass_names[] = {
	{ 0x01, 0x01, "IDE interface" },
	{ 0x01, 0x06, "SATA controller" },
	{ 0x02, 0x00, "Ethernet controller" },
	{ 0x03, 0x00, "VGA compatible controller" },
	{ 0x06, 0x00, "Host bridge" },
	{ 0x06, 0x01, "ISA bridge" },
	{ 0x06, 0x04, "PCI bridge" },
	{ 0x0c, 0x03, "USB controller" },
};

static const char* const pci_base_class_names[] = {
	"Unclassified device",
	"Mass storage controller",
	"Network controller",
	"Display controller",
	"Multimedia controller",
	"Memory controller",
	"Bridge",
	"Communication controller",
	"Generic system peripheral",
	"Input device controller",
	"Docking station",
	"Processor",
	"Serial bus controller",
	"Wireless controller",
	"Intelligent controller",
	"Satellite communications controller",
};

// Interrupt pins are named from A to D
static const char* const pci_irq_pin_names[] = { "", "A", "B", "C", "D" };

static const char* pci_class_name(const struct pci_device_t* device) {
	const size_t subclasses = (
		sizeof(pci_subclass_names) / sizeof(pci_subclass_names[0])
	);

	for (size_t i = 0; i < subclasses; i++) {
		if (
			pci_subclass_names[i].base == device->base_class
			&& pci_subclass_names[i].subclass == device->subclass
		) {
			return pci_subclass_names[i].name;
		}
	}

	const size_t bases = (
		sizeof(pci_base_class_names) / sizeof(pci_base_class_names[0])
	);

	if ((size_t)device->base_class < bases) {
		return pci_base_class_names[device->base_class];
	}

	return "Unknown device";
}

// [size=128K]
static void print_size(uint32_t size) {
	char number[16];
	const char* suffix = "";

	uint32_t value = size;
	if (size >= 1024 * 1024) {
		value = size / (1024 * 1024);
		suffix = "M";
	} else if (size >= 1024) {
		value = size / 1024;
		suffix = "K";
	}

	itoa((long)value, 10, false, true, number);
	printf(" [size=%s%s]", number, suffix);
}

static void print_bar(size_t index, const struct pci_bar_t* bar) {
	printf("\tRegion %x: ", index);

	if (bar->type == PCI_BAR_IO) {
		printf("I/O ports at %x", bar->base);
		print_size(bar->size);
		out("\n");
		return;
	}

	const char* width = "32";
	if (bar->type == PCI_BAR_MEM24) {
		width = "24";
	} else if (bar->type == PCI_BAR_MEM64) {
		width = "64";
	}

	printf(
		"Memory at %x (%s-bit, %s)",
		bar->base,
		width,
		bar->prefetchable ? "prefetchable" : "non-prefetchable"
	);
	print_size(bar->size);
	out("\n");
}

static void print_device(const struct pci_device_t* device, bool verbose) {
	printf(
		"%x:%x.%x %s: %x:%x",
		device->bus,
		device->device,
		device->function,
		pci_class_name(device),
		device->vendor,
		device->device_id
	);

	if (!verbose) {
		out("\n");
		return;
	}

	if (device->revision != 0) {
		printf(" (rev %x)", device->revision);
	}
	out("\n");

	if (device->subsystem_vendor != 0 || device->subsystem_id != 0) {
		printf("\tSubsystem: %x:%x\n", device->subsystem_vendor, device->subsystem_id);
	}

	if (device->irq_pin != 0 && (size_t)device->irq_pin <= 4) {
		printf(
			"\tInterrupt: pin %s routed to IRQ %u\n",
			pci_irq_pin_names[device->irq_pin],
			device->irq_line
		);
	}

	for (size_t i = 0; i < PCI_BAR_MAX; i++) {
		if (device->bar[i].type == PCI_BAR_NONE) {
			continue;
		}
		print_bar(i, &device->bar[i]);
	}
}

void cmd_lspci(const struct shell_args_t* args) {
	static struct pci_device_t devices[PCI_MAX_DEVICES];

	bool verbose = false;
	for (size_t i = 0; i < args->count; i++) {
		if (args->args[i].kind == TOKEN_FLAG && strcmp(args->args[i].text, "-V") == 0) {
			verbose = true;
			continue;
		}

		out("lspci: usage: lspci [-V]\n");
		return;
	}

	const int count = sys_pci_scan(devices, PCI_MAX_DEVICES);
	if (count < 0) {
		out("lspci: the PCI bus could not be read\n");
		return;
	}

	for (int i = 0; i < count; i++) {
		print_device(&devices[i], verbose);
	}
}
