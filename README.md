# 🔔 Sentry: sound alerts you can feel

**1st place, hearing category** · ZINC assistive devices hackathon

<p align="center">
  <img src="images/sentry-device.jpg" width="300" alt="Sentry wrist-worn prototype">
  <img src="images/sentry-award.jpg" width="300" alt="ZINC hackathon award, hearing disability category, 1,000 JD">
</p>

## The problem
Doorbells, alarms and other important sounds are easy to miss for people with hearing disabilities.

## The idea
Sentry is a wrist-worn prototype that turns audio alerts into clear sensory notifications, to improve safety and independence in daily life.

```mermaid
flowchart LR
  A[Important sound<br>doorbell, alarm] --> B[Sentry] --> C[Clear sensory alert] --> D[User]
```

## How we designed it
User-centred design, with people with hearing disabilities involved during development:
- **Simple** to use
- **Effective** sensory alerts
- **Low power** for everyday use

## Team
Built as a team project.

## Organisers
ZINC (Zain Jordan), Makerspace and the Crown Prince Foundation.

## Status
The team prototype is a wrist-worn unit with a small screen. The demo code below was written afterwards to show the idea.

## Demo firmware
`firmware/sentry_demo/sentry_demo.ino` is a **reference sketch written afterwards**. It is not the prototype's code, the hardware is assumed and it has not been tested on hardware.

```mermaid
flowchart LR
  M[Microphone<br>GPIO 34] --> E[ESP32<br>compare with room noise]
  E -- GPIO 25 --> V[Vibration motor]
  E -- I2C --> D[Small display]
```

| Part | Note |
|---|---|
| ESP32 board | Any common development board |
| Analog microphone module | For example MAX4466 |
| Coin vibration motor | Drive it through a transistor with a flyback diode |
| SSD1306 128x64 display | I2C |
| LiPo battery and charger | For wearing it |

To run it, install the **Adafruit SSD1306** and **Adafruit GFX** libraries, upload, and tune `TRIGGER_RATIO` and `MIN_LEVEL`.

**Limit:** it reacts to loud, continuous sounds and cannot tell a doorbell from other noise. Recognising specific sounds would need a trained audio classifier.

---

**Aws Gharaibeh** · Mechatronics engineering student · [All my projects](https://github.com/awsalgharaibeh) · [LinkedIn](https://www.linkedin.com/in/aws-gharaibeh-ba1755332/) · [Email](mailto:awsalgharaibeh@gmail.com)
