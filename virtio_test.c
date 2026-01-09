// Simple bare-metal test for virtio FIFO device
// This program reads the virtio MMIO registers to verify the device is present

#include <stdint.h>

// HTIF interface for output
volatile uint64_t tohost __attribute__((section(".htif")));
volatile uint64_t fromhost __attribute__((section(".htif")));

// Virtio FIFO device base address (from platform.h)
#define VIRTIO_FIFO_BASE 0x10001000

// Virtio MMIO register offsets
#define VIRTIO_MMIO_MAGIC_VALUE     0x000
#define VIRTIO_MMIO_VERSION         0x004
#define VIRTIO_MMIO_DEVICE_ID       0x008
#define VIRTIO_MMIO_VENDOR_ID       0x00c

// Expected values
#define VIRTIO_MMIO_MAGIC           0x74726976  // "virt"
#define VIRTIO_MMIO_VERSION_2       2

static inline uint32_t mmio_read32(uintptr_t addr) {
    return *(volatile uint32_t *)addr;
}

static void htif_putchar(char c) {
    while (tohost) {
        fromhost = 0;
    }
    tohost = (1ULL << 56) | (1ULL << 48) | c;
    while (tohost) {
        fromhost = 0;
    }
}

static void print_str(const char *s) {
    while (*s) {
        htif_putchar(*s++);
    }
}

static void print_hex(uint32_t val) {
    const char hex[] = "0123456789abcdef";
    htif_putchar('0');
    htif_putchar('x');
    for (int i = 28; i >= 0; i -= 4) {
        htif_putchar(hex[(val >> i) & 0xf]);
    }
}

static void htif_exit(int code) {
    while (tohost) {
        fromhost = 0;
    }
    tohost = (code << 1) | 1;
    while (1);
}

void main(void) {
    uint32_t magic, version, device_id, vendor_id;
    int pass = 1;

    print_str("=== Virtio FIFO Device Test ===\n");
    print_str("Reading virtio registers at ");
    print_hex(VIRTIO_FIFO_BASE);
    print_str("\n\n");

    // Read magic value
    magic = mmio_read32(VIRTIO_FIFO_BASE + VIRTIO_MMIO_MAGIC_VALUE);
    print_str("Magic value: ");
    print_hex(magic);
    if (magic == VIRTIO_MMIO_MAGIC) {
        print_str(" (OK: 'virt')\n");
    } else {
        print_str(" (FAIL: expected 0x74726976)\n");
        pass = 0;
    }

    // Read version
    version = mmio_read32(VIRTIO_FIFO_BASE + VIRTIO_MMIO_VERSION);
    print_str("Version: ");
    print_hex(version);
    if (version == VIRTIO_MMIO_VERSION_2) {
        print_str(" (OK: v2 modern)\n");
    } else {
        print_str(" (FAIL: expected 2)\n");
        pass = 0;
    }

    // Read device ID
    device_id = mmio_read32(VIRTIO_FIFO_BASE + VIRTIO_MMIO_DEVICE_ID);
    print_str("Device ID: ");
    print_hex(device_id);
    print_str(" (FIFO device)\n");

    // Read vendor ID
    vendor_id = mmio_read32(VIRTIO_FIFO_BASE + VIRTIO_MMIO_VENDOR_ID);
    print_str("Vendor ID: ");
    print_hex(vendor_id);
    print_str("\n");

    print_str("\n=== Test ");
    if (pass) {
        print_str("PASSED ===\n");
        htif_exit(0);
    } else {
        print_str("FAILED ===\n");
        htif_exit(1);
    }
}
