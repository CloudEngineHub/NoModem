/* SPDX-License-Identifier: AGPL-3.0-or-later */
/* The portable side of a DECT NR+ link as the radio behind lte_netif: dect_phone.c defines the calls of lte_ue.h (CONFIG_LTE_RADIO_DECT). There is no SIM,
 * and addresses are IPv6. lte_ue_tower.dl_khz is the channel, .pci the receiver's gain. */
#ifndef DECT_PHONE_H_
#define DECT_PHONE_H_
#include "dect_link.h"

/* The link while lte_netif runs, for the console's report; NULL: none has run. */
const struct dect_link *dect_phone_link(void);
/* Memory for a link, once: false: none. A device number and a short one by chance, kept while the board runs; the transmitter's step in the standard's code. */
bool dect_link_ready(struct dect_link *l, int32_t khz, int32_t ppb, int step);
#endif
