#ifndef RISCV_PCI_H
#define RISCV_PCI_H

#include <stdint.h>

uint16_t pci_config_read_reg(uint8_t bus, uint8_t device, uint8_t function, uint16_t offset);
void pci_config_write_reg(uint16_t data, uint8_t bus, uint8_t device, uint8_t function, uint16_t offset);
uint32_t pci_config_read_bar(uint8_t bus, uint8_t device, uint8_t function, uint8_t bar);
void pci_config_write_bar(uint32_t data, uint8_t bus, uint8_t device, uint8_t function, uint8_t bar);
uint16_t pci_check_vendor(uint8_t bus, uint8_t slot);
uint16_t pci_check_device(uint8_t bus, uint8_t slot);
// uint32_t pci_test(uint8_t bus, uint8_t slot, uint8_t function, uint8_t offset);

#endif //RISCV_PCI_H
