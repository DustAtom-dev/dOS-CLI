/*
	Program: dOS-CLI; Module: Userland; Library: LibC; File: pci.h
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

#ifndef _SYS_PCI_H
#define _SYS_PCI_H 1

#include <stdbool.h>
#include <stdint.h>

#define PCI_MAX_DEVICES 64
#define PCI_BAR_MAX 6

enum pci_header_type_t {
	PCI_HEADER_DEVICE,
	PCI_HEADER_PCI_BRIDGE,
};

enum pci_bar_type_t {
	PCI_BAR_NONE,  // the slot holds no register
	PCI_BAR_IO,
	PCI_BAR_MEM24,
	PCI_BAR_MEM32,
	PCI_BAR_MEM64,
};

struct pci_bar_t {
	uint32_t base;      // programmed base address
	uint32_t size;      // tested size in bytes, 0 = unknown
	uint8_t type;       // enum pci_bar_type_t
	bool prefetchable;  // memory only
};

struct pci_device_t {
	uint8_t bus;
	uint8_t device;
	uint8_t function;

	uint16_t vendor;
	uint16_t device_id;

	uint8_t revision;
	uint8_t base_class;
	uint8_t subclass;
	uint8_t header_type;  // bits 0-6: enum pci_header_type_t; bit 7: multifunction

	uint8_t irq_pin;
	uint8_t irq_line;

	uint16_t subsystem_vendor;
	uint16_t subsystem_id;

	struct pci_bar_t bar[PCI_BAR_MAX];
};

#endif
