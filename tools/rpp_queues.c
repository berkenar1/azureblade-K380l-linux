/* SPDX-License-Identifier: GPL-2.0-only */
/*
 * rpp_queues - Inspect AzurEngine / AzureBlade NPU Hardware Scheduler Queues
 */
#include <inttypes.h>
#include <stdio.h>
#include "../lib/rpp.h"

int main(int argc, char **argv)
{
	const char *dev = (argc > 1) ? argv[1] : "/dev/rpp0";
	struct rpp_ctx *ctx;
	struct rpp_dev_info info;
	struct rpp_sched_snapshot st;

	ctx = rpp_open(dev);
	if (!ctx) {
		perror(dev);
		return 1;
	}
	if (rpp_get_info(ctx, &info) < 0 || rpp_sched_status(ctx, &st) < 0) {
		perror("rpp_sched_status");
		rpp_close(ctx);
		return 1;
	}

	printf("%s (%s): BAR2 phys=0x%" PRIx64 " len=0x%" PRIx64 " (%s BAR)\n",
	       dev, info.bdf, info.bar2_phys, info.bar2_size,
	       info.small_bar ? "Small" : "Normal");
	printf("Global: CTRL=0x%08x IDLE_MASK=0x%08x SYNC=0x%08x CFG0=0x%08x CFG1=0x%08x\n",
	       st.ctrl, st.idle_mask, st.sync, st.cfg0, st.cfg1);
	printf("IRQ/Err: 0f8=0x%08x 0fc=0x%08x 100=0x%08x 104=0x%08x\n",
	       st.irq_stat[0], st.irq_stat[1], st.irq_stat[2], st.irq_stat[3]);
	printf("Comp:   ACK=0x%08x STATUS=0x%08x PAYLOAD_OFF=0x%08x CTRL=0x%08x\n",
	       st.comp_ack, st.comp_status, st.comp_payload_off, st.comp_ctrl);
	if (st.soc_valid)
		printf("SoC:    CORE_BUSY=0x%x (0=idle) CDMA_IDLE=0x%02x (0xff=all idle)\n\n",
		       st.core_busy, st.cdma_idle);
	else
		printf("\n");

	printf(" Q  STATE  HEAD_BASE   CUR_HEAD    TAIL        STATUS      CFG\n");
	printf("--  -----  ----------  ----------  ----------  ----------  ----------\n");
	for (unsigned q = 0; q < RPP_NUM_QUEUES; q++) {
		printf("%2u  %-5s  0x%08x  0x%08x  0x%08x  0x%08x  0x%08x\n",
		       q, st.q[q].idle ? "IDLE" : "BUSY",
		       st.q[q].head_base, st.q[q].cur_head,
		       st.q[q].tail, st.q[q].status, st.q[q].cfg);
	}

	rpp_close(ctx);
	return 0;
}
