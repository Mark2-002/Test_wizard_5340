# Test Wizard 5340

Test Wizard is a Zephyr/Nordic Connect SDK application for exercising the peripheral and connectivity features of Nordic nRF5340-based development kits. It runs a sequence of checks and reports progress through the UART console and onboard LEDs.

## Hardware

Supported configurations in `sample.yaml`:

- **nRF5340 DK** (`nrf5340dk/nrf5340/cpuapp`), with the **nRF7002 EK** Wi-Fi expansion shield (`SHIELD=nrf7002ek`).
- **nRF7002 DK** (`nrf7002dk/nrf5340/cpuapp`), which combines the nRF5340 and nRF7002.

The device-tree overlay configures four GPIO LEDs and an additional I2C controller. Attach suitable I2C peripherals to the configured bus if you want the scan to find a device.

## What it tests

At startup, the application runs these checks:

1. **GPIO LEDs:** cycles the four configured LEDs to confirm they can be controlled.
2. **I2C:** scans the two configured I2C buses for an acknowledging device and prints the first address found on each bus.
3. **Bluetooth Low Energy:** starts connectable advertising with a custom GATT service. A connected central can read and write its characteristic and enable notifications; the test sends notification data and tracks connection/notification progress.
4. **Wi-Fi:** requests a connection using the configured network credentials and waits for the network-connected event.
5. **IP connectivity:** after the Wi-Fi check, runs `net ping 8.8.8.8` from the shell.
6. **NFC Type 2 Tag:** a background thread emulates an NFC tag containing the URI `http://www.mlworkx.com` and logs NFC field events.

LED patterns and UART log messages indicate progress and results. The I2C scan reports only the first responding address on each bus; it is a basic presence check, not a full device diagnostic.

## Requirements

- nRF Connect SDK / Zephyr development environment and its supported toolchain
- `west`
- One of the supported development-kit configurations above
- An access point within range for the Wi-Fi check; for the nRF5340 DK, the nRF7002 EK shield is required
- A BLE central and NFC reader/tag-capable device for interactively checking those features
- Optional I2C peripherals connected to the configured I2C buses

## Configure Wi-Fi credentials

The project uses static Wi-Fi credentials configured by Kconfig. Set `CONFIG_WIFI_CREDENTIALS_STATIC_SSID` and `CONFIG_WIFI_CREDENTIALS_STATIC_PASSWORD` for your test network in a local configuration, and do not commit personal or production credentials to the repository.

## Build and flash

From an initialized nRF Connect SDK workspace, build for the nRF5340 DK with the nRF7002 EK:

```sh
west build -b nrf5340dk/nrf5340/cpuapp --sysbuild -- -DSHIELD=nrf7002ek
west flash
```

For the nRF7002 DK:

```sh
west build -b nrf7002dk/nrf5340/cpuapp --sysbuild
west flash
```

Open the development kit's UART console to view test output. Exact board target names and build options can vary with the installed nRF Connect SDK version.

## Test metadata

`sample.yaml` defines build-only integration configurations for both kits. These build checks verify that the application compiles for the listed targets; they do not by themselves run the hardware tests.
