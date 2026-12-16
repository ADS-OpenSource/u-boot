#include <clk.h>
#include <dm.h>
#include <ns16550.h>
#include <asm/io.h>
#include <asm/arch/IOAddress.h>

struct nvt_serial_clk {
    fdt_addr_t base;
    fdt_addr_t clk_offset;
    u32 clk_mask;
};

static struct nvt_serial_clk sclk[] = {
#ifdef CONFIG_TARGET_NA51103
    {0xf0280000, 0x78, 1 << 20},
    {0xf0290000, 0x78, 1 << 21},
    {0xf02a0000, 0x78, 1 << 22},
    {0xf02b0000, 0x78, 1 << 23}
#elif defined(CONFIG_TARGET_NA51089)
    {0xf0290000, 0x74, 1 << 10},
    {0xf0300000, 0x74, 1 << 11},
    {0xf0310000, 0x74, 1 << 22}
#elif defined(CONFIG_TARGET_NA51090) || defined(CONFIG_TARGET_NA51090_A64)
    {IOADDR_GLOBAL_BASE + 0x280000, 0x78, 1 << 20},
    {IOADDR_GLOBAL_BASE + 0x290000, 0x78, 1 << 21},
    {IOADDR_GLOBAL_BASE + 0x2a0000, 0x78, 1 << 22},
    {IOADDR_GLOBAL_BASE + 0x2b0000, 0x78, 1 << 23},
    {IOADDR_GLOBAL_BASE + 0x2c0000, 0x78, 1 << 24}
#elif defined(CONFIG_TARGET_NS02501)
    {IOADDR_GLOBAL_BASE + 0x290000, 0x74, 1 << 10},
    {IOADDR_GLOBAL_BASE + 0x300000, 0x74, 1 << 11},
    {IOADDR_GLOBAL_BASE + 0x310000, 0x74, 1 << 22},
#else
#error "No clock configuration found."
#endif
};

#ifdef CONFIG_DM_SERIAL
int nvt_serial_clk_enable(struct ns16550_plat *plat)
{
    int i;
    unsigned int reg;

    for(i = 0; i < sizeof(sclk)/sizeof(sclk[0]); i++) {
        if (plat->base == sclk[i].base) {
            reg = readl(IOADDR_CG_REG_BASE + sclk[i].clk_offset);
            reg |= sclk[i].clk_mask;
            writel(reg, IOADDR_CG_REG_BASE + sclk[i].clk_offset);
            return 0;
        }
    }

    debug("%s fail to enable clock for uart 0x%lx\n", __FUNCTION__, plat->base);
    return -ENXIO;
}
#else
int nvt_serial_plat_init(struct ns16550 *com_port, int baud_divisor)
{
    int i;
    unsigned int reg;

    for(i = 0; i < sizeof(sclk)/sizeof(sclk[0]); i++) {
        if (com_port == sclk[i].base) {
            reg = readl(IOADDR_CG_REG_BASE + sclk[i].clk_offset);
            reg |= sclk[i].clk_mask;
            writel(reg, IOADDR_CG_REG_BASE + sclk[i].clk_offset);
            return 0;
        }
    }

    debug("%s fail to enable clock for uart 0x%lx\n", __FUNCTION__, com_port);
    return -ENXIO;
}
#endif