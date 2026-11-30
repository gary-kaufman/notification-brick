# notification-brick
This script runs on a microcomputer that has an LED to notify a user when they get calls/texts. This project was created with Claude AI and the following markdown text is a summary of the function and setup to replicate this device.


## Description
A tiny desk device that lights up when your phone has a call, text, or notification, like earbuds dinging in your ear, but as a glowing LED. There is no companion app and no message details. The brick only tells you "go check your phone."

The brick pairs with your Android phone over Bluetooth as a **headset-style audio device**. When the phone sends sound to it (a ring, a text ding, a notification chime), the LED turns **red**. Press the brick's button and it goes back to **green**, ready for the next one.

| LED | Meaning |
|-----|---------|
| Green | Idle, waiting |
| Red | The phone rang or pinged. Go check it. |
| Button press | Clears the alert, back to green |

**Typical use:** phone stays in a bag, brick sits on your desk and lights up for calls/texts/notifications.

---

## What you need

- **An original ESP32-family board with classic Bluetooth.** This project uses the **M5Stack ATOM Lite** (small, has a built-in RGB LED and button, powered over USB-C).
  - Do **not** use ESP32-S2, S3, or C3 boards (including the ATOM S3). They don't support classic Bluetooth audio (A2DP), which this project depends on.
- A USB-C cable
- An Android phone (built and tested on a Samsung Galaxy)
- A computer with the Arduino IDE

No extra wiring or soldering is needed. The LED and button are built into the ATOM Lite.

---

## Software setup

### 1. Install the Arduino IDE
Download **Arduino IDE 2.x** from arduino.cc.

### 2. Add ESP32 board support
1. Open **File → Preferences** and add the Espressif board manager URL to *Additional boards manager URLs* (see Espressif's Arduino-ESP32 docs for the current URL).
2. Open **Tools → Board → Boards Manager**, search for **esp32** (by Espressif Systems), and install it.
3. Select **Tools → Board → M5Stack ATOM** (the ATOM Lite uses this board profile).

### 3. Install the libraries
- **FastLED**: install from **Tools → Manage Libraries**.
- **ESP32-A2DP** (by pschatzmann): this one may not appear in Library Manager. Download it from GitHub as a ZIP and install it via **Sketch → Include Library → Add .ZIP Library**.
- **AudioTools** (by pschatzmann): install it the same way if the A2DP library asks for it. This project used the `DevLab_AudioTools` package.

### 4. Connect the board and upload
1. Plug the ATOM Lite into your computer.
2. Select the board's serial port under **Tools → Port** (for example `COM7` on Windows).
3. If uploads fail or time out, set **Tools → Upload Speed → 115200**. This fixed the first upload on the original build.
4. Open the sketch (`[SKETCH FILENAME].ino`) and click **Upload**.

> **Sanity check first:** before the Bluetooth sketch, upload a simple blink test on the built-in LED. If that works, your board, port, and toolchain are good.

---

## Pairing with your phone
Test it by playing music or a sound on the phone. The LED should turn **red**. Press the brick's button to return to green.

---

## Making calls, texts, and notifications reach the brick

1. Power the brick over USB. The LED should turn **green** and the Serial Monitor (115200 baud) should print a ready line.
2. On the phone, open **Settings → Connections (or Connected devices) → Bluetooth** and scan for new devices.
3. Pair with the brick (it advertises as an audio device)
4. Change the `Audio device type` to be `Headphones`.
5. Your phone's audio should be on "ringer" not vibrate or silent because this device requires a sound to function.

> I use a Mode on my Samsung called Work. When Work is turned on, it turns my volume for calls and notifications up and connects to Bluetooth device `Notif-Brick`. Work mode also turns off all but a few app notifications that I might need. This is how I automate the steps to use this device easily. Then I simply put my phone away, and if I get calls/texts I will see on the brick and know to take my phone out.

> On my Samsung device, Do Not Disturb mode will automatically silence all calls/texts even if they're on the allowed list so the audio queue won't happen for the device. For this reason, I've opted to use the Work mode and have it set the volume up. Since my volume is running to the device which has no speaker, my calls/texts are still silent.


---

## How it works

1. The ESP32 runs an **A2DP sink**, which makes it look like a Bluetooth speaker or headset to the phone.
2. The phone streams audio to it when something makes a sound.
3. The sketch detects incoming audio and sets the built-in LED to red using FastLED.
4. The built-in button resets the LED to green.

---

## Notes and limitations

- The brick only knows that **audio arrived**, not what caused it, so it can't distinguish between a text and an app ping.
- Only one Bluetooth audio device can usually play at a time, so connecting your real earbuds may take over.
