#include <command.h>
#include <serial.h>
#include <dm.h>
#include <dm/device.h>
#include <dm/uclass.h>
#include <linux/errno.h>

static int do_serput(struct cmd_tbl *cmdtp, int flag, int argc, char * const argv[])
{
	const char *devname;
	const char *str;
	struct udevice *dev;
	const struct dm_serial_ops *ops;
	int ret, i;
	if (argc < 3) {
		printf("Usage: %s <serial-device-name> <string>\n", argv[0]);
		return CMD_RET_USAGE;
	}
	devname = argv[1];
	str = argv[2];
	/* Find device by name under UCLASS_SERIAL */
	ret = uclass_get_device_by_name(UCLASS_SERIAL, devname, &dev);
	if (ret) {
		printf("%s: cannot find serial device '%s' (err=%d)\n", __FUNCTION__, devname, ret);
		return CMD_RET_FAILURE;
	}

	/* Get ops and verify putc exists */
	ops = device_get_ops(dev);
	if (!ops || !ops->putc) {
		printf("%s: device '%s' has no putc op\n", __FUNCTION__, devname);
		return CMD_RET_FAILURE;
	}

	/* Send string bytes one by one */
	for (i = 0; str[i] != '\0'; i++) {
		do {
			ret = ops->putc(dev, str[i]);
		} while (ret == -EAGAIN);
	}
	return 0;
}

static int do_serget(struct cmd_tbl *cmdtp, int flag, int argc, char * const argv[])
{
	const char *devname;
	char *end;
	unsigned int length;
	struct udevice *dev;
	const struct dm_serial_ops *ops;
	int ret, i;

	if (argc < 3) {
		printf("Usage: %s <serial-device-name> <length>\n", argv[0]);
		return CMD_RET_USAGE;
	}

	devname = argv[1];
	length = simple_strtol(argv[2], &end, 0);

	if (end == argv[2]) {
		printf("serget: cannot get lenth\n");
	}

	/* Find device by name under UCLASS_SERIAL */
	ret = uclass_get_device_by_name(UCLASS_SERIAL, devname, &dev);
	if (ret) {
		printf("%s: cannot find serial device '%s' (err=%d)\n", __FUNCTION__, devname, ret);
		return CMD_RET_FAILURE;
	}

	/* Get ops and verify putc exists */
	ops = device_get_ops(dev);
	if (!ops || !ops->getc) {
		printf("%s: device '%s' has no getc op\n", __FUNCTION__, devname);
		return CMD_RET_FAILURE;
	}

	/* Send string bytes one by one */
	for (i = 0; i < length; i++) {
		do {
			ret = ops->getc(dev);
		} while (ret == -EAGAIN);
		printf("%c", (char)ret);
	}
	printf("\n");

	return 0;
}

static struct cmd_tbl test_commands[] = {
	U_BOOT_CMD_MKENT(put, 3, 3, do_serput, "", ""),
	U_BOOT_CMD_MKENT(get, 3, 3, do_serget, "", ""),
};

static __maybe_unused void serial_reloc(void)
{
	static int relocated;

	if (!relocated) {
		fixup_cmdtable(test_commands, ARRAY_SIZE(test_commands));
		relocated = 1;
	}
}

static int do_serial(struct cmd_tbl *cmdtp, int flag, int argc, char *const argv[])
{
	struct cmd_tbl *test_cmd;
	int ret;

#ifdef CONFIG_NEEDS_MANUAL_RELOC
	serial_reloc();
#endif

	if (argc < 2)
		return CMD_RET_USAGE;
	test_cmd = find_cmd_tbl(argv[1], test_commands,
				ARRAY_SIZE(test_commands));
	argc -= 2;
	argv += 2;
	if (!test_cmd || argc > test_cmd->maxargs)
		return CMD_RET_USAGE;

	ret = test_cmd->cmd(test_cmd, flag, argc, argv);

	return cmd_process_error(test_cmd, ret);
}



U_BOOT_CMD(
	serial,	4,	4,	do_serial,
	"Serial test commands",
	"put - send string to a DM serial device by name\n"
	"   <serial-device-name> <string>\n"
	"    Send <string> to the given DM serial device (uses putc op)\n"
	"serial get - get string from a DM serial device by name\n"
	"   <serial-device-name> <length>\n"
	"    Receive <length> characters from the given DM serial device (uses getc op)"
);