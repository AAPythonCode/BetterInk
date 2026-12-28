# BetterInk
The [Watchy](https://watchy.sqfmi.com/), a cool open-source watch made by SQFMI, was a great starting point for creating a DIY, open-source watch. However, it used older hardware and lacked many modern, consumer-focused features. So, my brother Aarnav and I decided to make it better! We started from scratch and added a color Sharp display, GPS, a LoRa antenna, a microphone, the latest ESP32-S3 chip, and even a QWIIC port for connecting external I2C modules! Now, that's how you make a watch... better.

> [!NOTE]
> There's some Q&A down below! Check it out for quick questions!

## What does it include?
Great question. On top of the original Watchy, we included...
 - A USB-C port, as an upgrade from the older micro-usb port
 - A colored E-Paper screen, to add color to the watch face and apps
 - A custom-made driver for the E-Paper screen, as the older E-Ink version did not include one
 - A GPS module to gather location data for potential live map directions
 - A microphone, used for controlling Home Assistant devices and other apps
 - A Qwiic port, to allow the watch to interface with external I2C modules and sensors
 - And a LoRa radio, to allow the watch to interface with the [Meshtastic](https://meshtastic.org/) network (go check it out, it's really dang cool!)

## Where can I check it out on ECAD software?
Feel free to visit our [JunctionEDA link](https://junctioneda.com/p/8cb2fd61-175b-47f4-8a28-e39f0c421764/edit?doc=b6778b90-1064-40a1-9fed-4c0b43ae9227) to look at the PCB and schematic for yourself.
> [!NOTE]
> The link is read-only, so you'll only able to view it as a spectator!

## What does it look like?

Feel free to admire it below! :)

## How much does it cost?
It costs $239.87, including taxes, shipping, and all of the components and the PCB + stencil.

### 3D Photos:

| Front | Back |
|:---:|:---:|
| <img width="380" alt="PCB_Front_3D" src="https://github.com/user-attachments/assets/868dfc4c-370f-478f-a8e6-fd6fcb74c3e6" /> | <img width="380" alt="PCB_Back_3D" src="https://github.com/user-attachments/assets/f4b7c7f8-f879-4133-bd2b-ba4d87749574" /> |

### PCB Images (not 3D):

| Front Layer Only | Back Layer Only | Full PCB |
|:---:|:---:|:---:|
| <img width="260" alt="PCB_front" src="https://github.com/user-attachments/assets/2bb0ba6a-f9be-4b37-b00a-67baf3fe7ddc" /> | <img width="260" alt="PCB_Back_Layer" src="https://github.com/user-attachments/assets/050295a8-76d3-481b-803b-73539947655d" /> | <img width="260" alt="PCB_Full" src="https://github.com/user-attachments/assets/4c7e9556-a933-4f3d-a0ef-bae2553b839c" /> |

### Schematic

| ESP32-S3 | LoRa | SHARP Display + GPS |
|:---:|:---:|:---:|
| <img width="386" alt="ESP32-S3 schematic" src="https://github.com/user-attachments/assets/ed8085a9-1655-43a0-b92c-c8eaf94d0221" /> | <img width="221" alt="LoRa schematic" src="https://github.com/user-attachments/assets/08587a03-e3c4-4516-bd02-db6d1a99284c" /> | <img width="135" alt="SHARP Display and GPS schematic" src="https://github.com/user-attachments/assets/4db19813-402f-48cf-8a5c-ab2164627279" /> |

| Power & Battery | USB |
|:---:|:---:|
| <img width="380" alt="Power and Battery schematic" src="https://github.com/user-attachments/assets/63b8acf3-2313-4e32-9f11-16a464cb559a" /> | <img width="360" alt="USB schematic" src="https://github.com/user-attachments/assets/ae38e14f-e5aa-479b-8949-f6ebae412a84" /> |

| Accelerometer | Microphone |
|:---:|:---:|
| <img width="290" alt="Accelerometer schematic" src="https://github.com/user-attachments/assets/73179725-32ab-44cc-b14e-e08f71536fec" /> | <img width="235" alt="Microphone schematic" src="https://github.com/user-attachments/assets/43a147c5-ff54-4d29-8312-1670dd64b5f9" /> |

| Buttons | Vibration Motor |
|:---:|:---:|
| <img width="380" alt="Buttons schematic" src="https://github.com/user-attachments/assets/c9a702dc-a7d4-411e-be93-7a4bb15fce60" /> | <img width="218" alt="Vibration Motor schematic" src="https://github.com/user-attachments/assets/aa0342e6-038d-4c1f-ab4e-7164c9ecf324" /> |

| Boost Converter (5V) | Qwiic Port |
|:---:|:---:|
| <img width="223" alt="Boost Converter schematic" src="https://github.com/user-attachments/assets/49590463-331c-4515-86e8-e072944df314" /> | <img width="161" alt="Qwiic Port schematic" src="https://github.com/user-attachments/assets/aa15e2f1-7914-4987-add5-552d3a251636" /> |

##### Full:

<img width="982" height="627" alt="Screenshot 2026-12-25 at 9 47 22 PM" src="https://github.com/user-attachments/assets/7ed81ab0-bb3c-49a8-9210-3f548e3bffa1" />



> [!TIP]
> Questions? Look down below for some quick Q&A:



### What is Qwiic?
Qwiic is a plug-and-play sort of system - essentially, you can plug modules into a Qwiic port - and if there's code for it, it works INSTANTLY! You can't plug it in backwards - and no soldering!


### What is LoRa?
Wireless LoRa is a radio technology that handles how signals travel through the air. To build a working network on top of it, you pair a  radio chipset - in the BetterInk, we're using a Seeed Studio Wio - with a higher-level protocol like Meshtastic for peer-to-peer offline communtication!

### What is Watchy by SQFMI?
Watchy is an older project, developed by SQFMI, to bring the world's first highly-rated open-source watch to the market! Go check out their project on [their website](https://watchy.sqfmi.com/)!

### How much does one cost?
It's a bit pricey for just one - $249 - but that's mainly due to assembly and shipping!

