/*
	Program: dOS-CLI; Module: Kernel; Architecture: x86_64, 64-bit; File: pci.h
	Copyright (C) 2026  DustAtom  <DustAtom.dev@proton.me>

	dOS-CLI is free software: you can redistribute it and/or modify
	it under the terms of the Free Software Foundation, either version 3 of the License, or
	(at your option) any later version.

	dOS-CLI is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#ifndef _KERNEL_PCI_H
#define _KERNEL_PCI_H

#include <stddef.h>

#include <sys/pci.h>

void pci_scan(void);
size_t pci_device_count(void);
const struct pci_device_t* pci_device_at(size_t index);

#endif
