/* SPDX-License-Identifier: GPL-2.0+ */
/*
 * Copyright 2024 Novatek, Inc
 *
 * Serial DM U-Boot driver for Novatek SoCs
 */

#ifndef _SERIAL_NVT_H_
#define _SERIAL_NVT_H_

#ifdef CONFIG_DM_SERIAL
int nvt_serial_plat_init(struct ns16550 *com_port, int baud_divisor);
#else
int nvt_serial_clk_enable(struct ns16550_plat *plat);
#endif

#endif
