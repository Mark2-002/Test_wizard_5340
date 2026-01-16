/*
 * Copyright (c) 2016 Intel Corporation
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/drivers/i2c.h>
#include <zephyr/bluetooth/bluetooth.h>
#include <zephyr/bluetooth/hci.h>
#include "ble.c"
#include "wifi.c"
#include <zephyr/shell/shell.h>
#include <zephyr/shell/shell_uart.h>
#include <nfc_t2t_lib.h>
#include <nfc/ndef/msg.h>
#include <nfc/ndef/text_rec.h>
#include <nfc/ndef/uri_msg.h>
#include <nfc/ndef/record.h>
extern const struct shell *shell_backend_uart_get_ptr(void);

#define K_MSEC1 200
#define LED0_NODE DT_ALIAS(led0)
#define LED1_NODE DT_ALIAS(led1)
#define LED2_NODE DT_ALIAS(led2)
#define LED3_NODE DT_ALIAS(led3)
#define I2C0_NODE DT_ALIAS(i2c1)
#define I2C1_NODE DT_ALIAS(i2c2)
static const struct gpio_dt_spec led11 = GPIO_DT_SPEC_GET(LED0_NODE, gpios);
static const struct gpio_dt_spec led22 = GPIO_DT_SPEC_GET(LED1_NODE, gpios);
static const struct gpio_dt_spec led33 = GPIO_DT_SPEC_GET(LED2_NODE, gpios);
static const struct gpio_dt_spec led44 = GPIO_DT_SPEC_GET(LED3_NODE, gpios);
const struct device *i2c_dev0;
const struct device *i2c_dev1;
// static const struct i2c_dt_spec i2c_dev0 = I2C_DT_SPEC_GET(I2C0_NODE);

int blink_Test(void)
{
	printk(":::::::::Starting Blinky Test::::::::::\n");
	for (int8_t i = 5; i >= 0; i--)
	{
		printk("%d\r", i);
		k_msleep(1000);
	}
	printk("\n");
	k_msleep(1000);
	int ret;
	int count = 0;
	if (!gpio_is_ready_dt(&led11) || !gpio_is_ready_dt(&led22) || !gpio_is_ready_dt(&led33) || !gpio_is_ready_dt(&led44))
	{
		return 0;
	}
	if (ret < 0)
	{
		return 0;
	}
	while (count < 10)
	{
		gpio_pin_set_dt(&led11, 1);
		k_msleep(K_MSEC1);
		gpio_pin_set_dt(&led33, 0);
		gpio_pin_set_dt(&led22, 1);
		k_msleep(K_MSEC1);

		gpio_pin_set_dt(&led11, 0);
		gpio_pin_set_dt(&led44, 1);
		k_msleep(K_MSEC1);

		gpio_pin_set_dt(&led22, 0);
		gpio_pin_set_dt(&led33, 1);
		k_msleep(K_MSEC1);

		gpio_pin_set_dt(&led44, 0);

		/* 2nd */
		// gpio_pin_set_dt(&led11, 1);
		// k_msleep(K_MSEC1);
		// gpio_pin_set_dt(&led33, 0);
		// k_msleep(K_MSEC1);
		// gpio_pin_set_dt(&led22, 1);
		// k_msleep(K_MSEC1);
		// gpio_pin_set_dt(&led11, 0);
		// k_msleep(K_MSEC1);
		// gpio_pin_set_dt(&led44, 1);
		// k_msleep(K_MSEC1);
		// gpio_pin_set_dt(&led22, 0);
		// k_msleep(K_MSEC1);
		// gpio_pin_set_dt(&led33, 1);
		// k_msleep(K_MSEC1);
		// gpio_pin_set_dt(&led44, 0);

		count++;
	}
	gpio_pin_set_dt(&led33, 0);

	printk("Blinky Test is completed\n");
	return 0;
}

int i2c_Test()
{
	uint8_t buf;
	int ret;
	int count = 0;
	uint8_t x;
	printk("::::::::::::Starting i2c Test:::::::::::\n");

	for (int8_t i = 5; i > 0; i--)
	{
		printk("%d\r", i);
		gpio_pin_set_dt(&led22, 1);
		k_msleep(500);
		gpio_pin_set_dt(&led22, 0);
		k_msleep(500);
	}

	printk("\nI2C0 Scanning....\n");
	gpio_pin_set_dt(&led11, 1); /* Process start LED */
	count = 0;
	k_msleep(10);
	i2c_dev0 = DEVICE_DT_GET(I2C0_NODE);
	for (uint8_t addr = 0x03; addr <= 0x77; ++addr)
	{
		/* Try to read 1 byte. If device ACKs, return 0. */
		ret = i2c_read(i2c_dev0, &buf, 1, addr);
		if (ret == 0)
		{
			x = addr;
			printk(" Found device at 0x%02x\n", addr);
			count++;
			break;
			return 0;
		}
		// else
		// {
		// 	printk("NF");
		// }

		k_msleep(1);
	}
	printk("c=%d", count);
	if (count == 1)
	{
		gpio_pin_set_dt(&led22, 1); /* Device found LED */
		printk("Indication led2 on\n");
	}
	else
	{
		gpio_pin_set_dt(&led22, 0); /* Device found LED */
	}
	printk("I2C Test is completed I2c0\n");

	printk("\nI2C1 Scanning....\n");
	count = 0;
	i2c_dev1 = DEVICE_DT_GET(I2C1_NODE);
	for (uint8_t addr = 0x03; addr <= 0x77; ++addr)
	{
		/* Try to read 1 byte. If device ACKs, return 0. */
		ret = i2c_read(i2c_dev1, &buf, 1, addr);
		if (ret == 0)
		{
			x = addr;
			printk(" Found device at 0x%02x\n", addr);
			count++;
			break;
			return 0;
		}
		// else
		// {
		// 	printk("NF");
		// }
		k_msleep(1);
	}
	printk("c=%d", count);
	if (count == 1)
	{
		gpio_pin_set_dt(&led33, 1); /* Device found LED */
		printk("indication led3 on\n");
	}
	else
	{
		gpio_pin_set_dt(&led33, 0); /* Device found LED */
	}
	k_msleep(1000);
	gpio_pin_set_dt(&led44, 1); /* Device found LED */
	k_msleep(5000);
	printk("I2C Test is completed I2c1\n");
	gpio_pin_set_dt(&led11, 0);
	gpio_pin_set_dt(&led22, 0);
	gpio_pin_set_dt(&led33, 0);
	gpio_pin_set_dt(&led44, 0);
}

int ble_Test()
{
	int ret;
	uint8_t count = 0;
	printk(":::::::::::::Starting BLE Test::::::::::\n");
	for (int8_t i = 5; i >= 0; i--)
	{
		printk("%d\r", i);
		gpio_pin_set_dt(&led33, 1);
		k_msleep(500);
		gpio_pin_set_dt(&led33, 0);
		k_msleep(500);
	}
	printk("\n");
	ble_init();
	k_msleep(100);
	ret = start_advertising(); /* Led indication is inside this function */
	if (!ret)
	{
		gpio_pin_set_dt(&led11, 1);
	}

	int16_t start_time1 = k_uptime_get_32() / 1000;
	for (int8_t d = 0; d < 25; d++)
	{
		data[d] = d + 1;
	}
	while (count < 20)
	{
		int16_t val_time = k_uptime_get_32() / 1000;
		// printk("\nval=%d\n", val_time);
		if (ble_connected && notify_enabled)
		{
			int ret = notify_data();
			gpio_pin_toggle_dt(&led33);
			data[0] = count;
			start_time1 = k_uptime_get_32() / 1000;
			count++;
		}
		else if (ble_connected)
		{
			start_time1 = k_uptime_get_32() / 1000;
			gpio_pin_set_dt(&led22, 1);
		}
		else if (!ble_connected)
		{
			gpio_pin_set_dt(&led22, 0);
		}
		else if ((val_time - start_time1) > 20)
		{
			printk("Time Out\n");
			break;
		}
		k_msleep(1000);
	}
	printk("c=%d", count);
	if (count == 20)
	{
		gpio_pin_set_dt(&led33, 1);
	}
	else
	{
		gpio_pin_set_dt(&led33, 0);
	}
	ble_deinit();
	k_msleep(1000);
	gpio_pin_set_dt(&led44, 1);

	printk("BLE Test is completed\n");
	k_msleep(4000);
	gpio_pin_set_dt(&led11, 0);
	gpio_pin_set_dt(&led22, 0);
	gpio_pin_set_dt(&led33, 0);
	gpio_pin_set_dt(&led44, 0);
	return 0;
}

int wifi_test(void)
{
	printk(":::::::::::Starting Wi-Fi Test::::::::::\n");
	for (int8_t i = 5; i >= 0; i--)
	{
		printk("%d\r", i);
		gpio_pin_set_dt(&led44, 1);
		k_msleep(500);
		gpio_pin_set_dt(&led44, 0);
		k_msleep(500);
	}

	if (dk_leds_init() != 0)
	{
		LOG_ERR("Failed to initialize the LED library");
	}

	// LOG_INF("Initializing Wi-Fi driver");
	/* Sleep to allow initialization of Wi-Fi driver */
	k_msleep(1000);

	/* STEP 7 - Initialize and add the callback function for network events */
	net_mgmt_init_event_callback(&mgmt_cb, net_mgmt_event_handler, EVENT_MASK);
	net_mgmt_add_event_callback(&mgmt_cb);

#ifdef CONFIG_WIFI_CREDENTIALS_STATIC
	/* STEP 9.1 - Declare the variable for the network configuration parameters */
	struct wifi_connect_req_params cnx_params;
	memset(&cnx_params, 0, sizeof(cnx_params));

	/* STEP 9.2 - Get the network interface */
	struct net_if *iface = net_if_get_first_wifi();
	if (iface == NULL)
	{
		LOG_ERR("Returned network interface is NULL");
		return -1;
	}
	else
	{
		gpio_pin_set_dt(&led11, 1);
	}

	struct net_linkaddr *link_addr = net_if_get_link_addr(iface);

	// Check if the MAC address is all Zeros
	bool hardware_missing = true;
	// If pointer is valid, check the 6 bytes
	if (link_addr && link_addr->addr)
	{
		printk("MAC Address: ");
		for (int i = 0; i < 6; i++)
		{
			printk("%02X:", link_addr->addr[i]); // Print it to see
			if (link_addr->addr[i] != 0x00)
			{
				hardware_missing = false; // Found a non-zero byte!
			}
		}
		printk("\n");
	}

	/* STEP 10 - Populate cnx_params with the network configuration */
	wifi_args_to_params(&cnx_params);

	/* STEP 11 - Call net_mgmt() to request the Wi-Fi connection */
	printk("Connecting to Wi-Fi\n");
	int err = net_mgmt(NET_REQUEST_WIFI_CONNECT, iface, &cnx_params, sizeof(struct wifi_connect_req_params));
	if (err)
	{
		LOG_ERR("Connecting to Wi-Fi failed, err: %d", err);
		return ENOEXEC;
	}

#endif // CONFIG_WIFI_CREDENTIALS_STATIC

	k_sem_take(&run_app, K_NO_WAIT);
	if (!hardware_missing)
	{
		for (int t = 0;; t++)
		{
			gpio_pin_set_dt(&led22, 1);
			k_msleep(500);
			gpio_pin_set_dt(&led22, 0);
			k_msleep(500);

			if (wifi_connected)
			{
				gpio_pin_set_dt(&led22, 1);
				gpio_pin_set_dt(&led33, 1);
				break;
			}
			else
			{
				gpio_pin_set_dt(&led33, 0);
			}
		}
	}

	return 0;
}
bool nfc_flag = 1;
#define MAX_REC_COUNT 1
#define NDEF_MSG_BUF_SIZE 256

static void nfc_callback(void *context, nfc_t2t_event_t event, const uint8_t *data, size_t data_len)
{
	switch (event)
	{
	case NFC_T2T_EVENT_FIELD_ON:
		printf("NFC tag Field event\n");
		break;
	case NFC_T2T_EVENT_FIELD_OFF:
		printf("NFC tag write event\n");
		break;
	default:
		printf("Unknown NFC event\n");
		break;
	}
}
void nfc_write(void *p1, void *p2, void *p3)
{
	ARG_UNUSED(p1);
	ARG_UNUSED(p2);
	ARG_UNUSED(p3);

	static const uint8_t uri[] = "mlworkx.com";
	uint8_t ndef_mdg_buf[128];
	size_t len = sizeof(ndef_mdg_buf);

	nfc_ndef_uri_msg_encode(
		NFC_URI_HTTP_WWW,
		uri,
		sizeof(uri) - 1,
		ndef_mdg_buf,
		&len);

	nfc_t2t_setup(nfc_callback, NULL);
	nfc_t2t_payload_set(ndef_mdg_buf, len);
	nfc_t2t_emulation_start();

	while (nfc_flag == 1)
	{
		k_sleep(K_MSEC(100));
	}

	nfc_t2t_emulation_stop();
	nfc_t2t_done();
}
int main(void)
{
	const struct shell *shell = shell_backend_uart_get_ptr();
	gpio_pin_configure_dt(&led11, GPIO_OUTPUT_INACTIVE);
	gpio_pin_configure_dt(&led22, GPIO_OUTPUT_INACTIVE);
	gpio_pin_configure_dt(&led33, GPIO_OUTPUT_INACTIVE);
	gpio_pin_configure_dt(&led44, GPIO_OUTPUT_INACTIVE);
	printk("======================================\n::::::::Welcome To Test Wizard::::::::\n======================================\n");
	blink_Test();
	i2c_Test();
	ble_Test();
	wifi_test();
	shell_execute_cmd(shell, "net ping 8.8.8.8");
	k_msleep(4000);
	gpio_pin_set_dt(&led44, 1);
	k_msleep(4000);
	gpio_pin_set_dt(&led11, 0);
	gpio_pin_set_dt(&led22, 0);
	gpio_pin_set_dt(&led33, 0);
	gpio_pin_set_dt(&led44, 0);
	printk("::::::::::::Test is complete:::::::::::::");
	return 0;
}
K_THREAD_DEFINE(
	nfc_thread_id,
	1024,
	nfc_write,
	NULL, NULL, NULL,
	5,
	0,
	0);