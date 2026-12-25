---
title: "BetterInk"
github: "https://github.com/AAPythonCode/BetterInk/"
description: "Everything in a watch, but better.™"
created_at: "2026-12-06"
total_time: "27.5h"
---

**Collaborators: AAPythonCode and TheOtherTwinCoder (Ayaan Dhir and Aarnav Dhir**)


## December 15th, 2026: Planned the features

So what are we going to be including in this watch? Great question. 

Here's what me and my brother came up with (we didn't want it to be overkill, but it NEEDS TO BE COOL):

 - A LoRa radio, since my brother and I recently found about this cool thing known as meshtastic that enables people to chat on a private network that runs on other meshtastic users! Pretty cool, huh?
 - A Qwiic port, because we want to create specialized modules that can connect and enhance the watch, such as an IR module
 - A USB-C port, as Micro-USB is ancient (released in 2007 btw and no one uses it anymore :( )
 - A digital microphone, since I wanted Home Assistant to be able to be controlled by the watch using voice commands
 - A GPS, for location data and potentially map directions
 - The colored E-Ink display, since black and white were too boring!

Now that should do it :)

Here's the actual image of our whiteboard:

<img width="3213" height="5712" alt="IMG_9350" src="https://github.com/user-attachments/assets/bc8114df-86cc-4efa-bb8b-e40180fd7ab7" />

**Total time spent: 1.5h**

## December 17th-22nd, 2026: Finished the Schematic!
That took long. VERY long...

Why? Well, we had to check *just a few* datasheets from all of the components that we promptly decided on, which we then used as guidelines to wire the components to the ESP32-S3! It wasn't much of a hassle, but there were quite a few pages in those documents!

We modeled everything on JunctionEDA, since we found that multiple people could edit and route it, and it was based on KiCad (which we used widely)! Plus, it also imported schematic and footprint files from other companies, which was really helpful!

We were also able to follow the layout that the original Watchy schematic used, so it looks like it was unchanged, except for the LoRa, Qwiic, USB-C port, microphone, and gps :)

Moreover, we also had to add a few modules to help the other key features of this watch run properly, such as the TPS61222DCK to run the new e-ink driver.

Here's images of the final result for you to admire:

‌

**The full schematic (some of the critical components were already included from the original Watchy):**

<img width="1430" height="905" alt="Screenshot 2026-12-24 at 7 36 28 PM" src="https://github.com/user-attachments/assets/d7379aba-f1c5-4845-b765-8f307e06504c" />

**The USB-C port:**

<img width="1178" height="744" alt="Screenshot 2026-12-24 at 7 37 49 PM" src="https://github.com/user-attachments/assets/3f03de28-f517-46ca-b155-e8b1452c54ca" />

**Qwiic Port:**

<img width="466" height="454" alt="Screenshot 2026-12-24 at 7 40 05 PM" src="https://github.com/user-attachments/assets/91c2d19c-2493-40a2-9de9-8e1d8f2ad6f6" />

**GPS + E-Ink driver:**

<img width="264" height="479" alt="Screenshot 2026-12-24 at 7 40 42 PM" src="https://github.com/user-attachments/assets/4c1e95a4-7271-47c7-9967-3c617927f282" />

**Microphone:**

<img width="825" height="818" alt="Screenshot 2026-12-24 at 7 56 48 PM" src="https://github.com/user-attachments/assets/0b5d7e82-8333-469a-b3bb-85123b322383" />

**Total time spent: ~14.5h - split over around a week**

## December 23rd-25th, 2026: Finished the PCB!
Routing is a nightmare in itself. Now imagine 392 vias, 4 layers, and a good, *GOOD* amount of components sandwiched on a board. Those wires have to go somewhere, and even three layers (we were able to use the 3.3v layer for specific pins) almost barely fit! I had to route some components, and right after I was done, I had to somehow move half of the wires into some kind of non-existent space on the already-cluttered board to make space for other wires. 

Honestly, after we were around 80% done with the routing, we searched up and were shocked to realize that we could have used the In.2 layer all along (3.3v layer) to route some components! If it was not for that layer, our board probably would have an atom of space left over after satisfying that dang DRC! (Though it is important to satisfy the DRC)

Anyways, we were able to arrange the components with some space to spare for the routing. They somehow fit quite nicely on a board just bigger than what Watchy used, so we were pretty happy with the compact design!

Here's the final result (my hands hurt, so you'd better admire it or else 😈! but jokes aside it looks good):

‌

**3D model of the PCB w/ all components:**

<img width="541" height="654" alt="Screenshot 2026-12-25 at 11 20 03 AM" src="https://github.com/user-attachments/assets/66e0a1f7-3906-4b34-9224-7928c1f61556" />

**Full PCB (all layers on, you can see why it took sooo long!!!):**

<img width="631" height="746" alt="Screenshot 2026-12-25 at 11 21 00 AM" src="https://github.com/user-attachments/assets/c614c5f2-c8aa-43f8-8e1a-3b753cc2fcbd" />

**Just F.Cu:**

<img width="566" height="717" alt="Screenshot 2026-12-25 at 11 22 01 AM" src="https://github.com/user-attachments/assets/52d2bc28-38c7-4cb2-b538-d7c068af19ba" />

**Just B.Cu:**

<img width="579" height="719" alt="Screenshot 2026-12-25 at 11 24 21 AM" src="https://github.com/user-attachments/assets/1fe76e11-fc0c-49d2-8b62-281a7af5a653" />

**Just In.1 (there's so much going on, I know):**

<img width="594" height="719" alt="Screenshot 2026-12-25 at 11 25 00 AM" src="https://github.com/user-attachments/assets/86cd7805-04ad-456c-ae20-8a06bb7081ed" />

**Just In.2 (our life and savior tysm):**

<img width="570" height="682" alt="Screenshot 2026-12-25 at 11 25 48 AM" src="https://github.com/user-attachments/assets/88c0877b-014c-421a-990b-fe2d8066faa8" />

**Total time spent: 11.5h - split over 3 days**
