
#include <errno.h>
#include <stddef.h>
#include <string.h>
#include <stdio.h>
#include <zephyr/kernel.h>
#include <zephyr/types.h>
#include <zephyr/logging/log.h>

#include <dk_buttons_and_leds.h>

/* STEP 3 - Include the necessary header files */
#include <zephyr/net/net_mgmt.h>
#include <zephyr/net/wifi_mgmt.h>
#include <zephyr/net/wifi_credentials.h>

LOG_MODULE_REGISTER(Lesson2_Exercise2, LOG_LEVEL_INF);

/* STEP 4 - Define a macro for the relevant network events */
#define EVENT_MASK (NET_EVENT_L4_CONNECTED | NET_EVENT_L4_DISCONNECTED)

/* STEP 5 - Declare the callback structure for Wi-Fi events */
static struct net_mgmt_event_callback mgmt_cb;

/* STEP 6.1 - Define the boolean connected and the semaphore run_app */
static bool wifi_connected;
static K_SEM_DEFINE(run_app, 0, 1);


/* STEP 6.2 - Define the callback function for network events */
static void net_mgmt_event_handler(struct net_mgmt_event_callback *cb,
                                   uint32_t mgmt_event, struct net_if *iface)
{
    if ((mgmt_event & EVENT_MASK) != mgmt_event)
    {
        return;
    }
    if (mgmt_event == NET_EVENT_L4_CONNECTED)
    {
        LOG_INF("Network connected");
        wifi_connected = true;
        dk_set_led_on(DK_LED1);
        // if (mgmt_event == NET_EVENT_IPV4_DHCP_BOUND)
        // {
        //     LOG_INF("DHCP bound");
        //     print_dhcp_ip(cb);
        // }
        k_sem_give(&run_app);
        return;
    }
    if (mgmt_event == NET_EVENT_L4_DISCONNECTED)
    {
        if (wifi_connected == false)
        {
            LOG_INF("Waiting for network to be connected");
        }
        else
        {
            dk_set_led_off(DK_LED1);
            LOG_INF("Network disconnected");
            wifi_connected = false;
        }
        k_sem_reset(&run_app);
        return;
    }
}

#ifdef CONFIG_WIFI_CREDENTIALS_STATIC
/* STEP 8 - Define the function to populate the Wi-Fi credential parameters */
static int wifi_args_to_params(struct wifi_connect_req_params *params)
{

    /* STEP 8.1 - Populate the SSID and password */
    params->ssid = CONFIG_WIFI_CREDENTIALS_STATIC_SSID;
    params->ssid_length = strlen(params->ssid);

    params->psk = CONFIG_WIFI_CREDENTIALS_STATIC_PASSWORD;
    params->psk_length = strlen(params->psk);

    /* STEP 8.2 - Populate the rest of the relevant members */
    params->channel = WIFI_CHANNEL_ANY;
    params->security = WIFI_SECURITY_TYPE_PSK;
    params->mfp = WIFI_MFP_OPTIONAL;
    params->timeout = SYS_FOREVER_MS;
    params->band = WIFI_FREQ_BAND_UNKNOWN;
    memset(params->bssid, 0, sizeof(params->bssid));
    return 0;
}
#endif // CONFIG_WIFI_CREDENTIALS_STATIC