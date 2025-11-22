#include <pci.h>

uint64_t pci = 0x30000000;

uint16_t pci_config_read_reg(uint8_t bus, uint8_t device, uint8_t function, uint16_t offset) {
    uint64_t lbus = (uint64_t) bus;
    uint64_t ldevice = (uint64_t) device;
    uint64_t lfunction = (uint64_t) function;

    uint64_t address = pci + (lbus << 20 | ldevice << 15 | lfunction << 12 | offset);
    return *(uint16_t*)(address);
}

void pci_config_write_reg(uint16_t data, uint8_t bus, uint8_t device, uint8_t function, uint16_t offset) {
    uint64_t lbus = (uint64_t) bus;
    uint64_t ldevice = (uint64_t) device;
    uint64_t lfunction = (uint64_t) function;

    uint64_t address = pci + (lbus << 20 | ldevice << 15 | lfunction << 12 | offset);

    *(uint16_t*)(address) = data;
}

uint32_t pci_config_read_bar(uint8_t bus, uint8_t device, uint8_t function, uint8_t offset) {
    uint64_t lbus = (uint64_t) bus;
    uint64_t ldevice = (uint64_t) device;
    uint64_t lfunction = (uint64_t) function;

    uint64_t address = pci + (lbus << 20 | ldevice << 15 | lfunction << 12 | offset);

    return *(uint32_t*)(address);
}

void pci_config_write_bar(uint32_t data, uint8_t bus, uint8_t device, uint8_t function, uint8_t offset) {
    uint64_t lbus = (uint64_t) bus;
    uint64_t ldevice = (uint64_t) device;
    uint64_t lfunction = (uint64_t) function;

    uint64_t address = pci + (lbus << 20 | ldevice << 15 | lfunction << 12 | offset);

    *(uint32_t*)(address) = data;
}

uint16_t pci_check_vendor(uint8_t bus, uint8_t slot) {
    uint16_t vendor = pci_config_read_reg(bus, slot, 0, 0);
    return vendor;
}

uint16_t pci_check_device(uint8_t bus, uint8_t slot) {
    uint16_t device = pci_config_read_reg(bus, slot, 0, 2);
    return device;
}

// uint32_t pci_test(uint8_t bus, uint8_t slot, uint8_t function, uint8_t offset) {
//     uint64_t address = pci + (((bus * 256) + (slot * 8) + function) * 4096) + (offset & 0xFC);
//     return *(uint32_t*)(address);
// }
