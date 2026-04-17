# The Secure Keypad
## [Simulation proteus file](https://drive.google.com/file/d/1uJh_zUaM953sB7oCMvHX5O5vE7gj9Yoj/view?usp=sharing)



https://github.com/user-attachments/assets/f943e6ad-4848-4cdb-9763-9b6f7be362cc


---
### **Project Summary**

This project is a security access system for an STM32 microcontroller. It uses a 4x3 keypad for password entry, a 7-segment display for showing the number of failed attempts, LEDs for system status, and external interrupts for emergency reset and doorbell events. The system follows a simple state machine with three main states:
- Locked
- Unlocked
- Alarm

A correct password unlocks the system, incorrect attempts increase the failure counter, and repeated failures trigger the alarm state.

---
### **How to Use**

1. Power on the system.
2. The display starts at 0 and the system begins in locked mode.
3. Enter the password on the keypad: ****
4. If the password is correct, the system becomes unlocked and the success LED turns on.
5. Press # to lock the system again.
6. If the password is entered incorrectly several times, the failure counter increases and the alarm state is activated.
7. Press the emergency reset button to clear the alarm and return to the locked state.
8. Press the doorbell button to trigger the bell indicator.
---
### Tools:
- Clion
- Proteus
- STM32

## STM32F4 template
This is a cmake project template for using the STM32-base project with a STM32F4 series device based on
[STM32-base project](https://github.com/STM32-base/STM32-base).
