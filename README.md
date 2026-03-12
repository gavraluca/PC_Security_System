# PC_Security_System
I developed a laser based security perimeter designed to protect my PC and workspace. 
The system detects when a specific area is accessed, triggers an alarm, and sends a photo of the intruder to my phone.

Technologies I used:
Hardware: Arduino board, KY-008 Laser, Photoresistor (LDR), Active Buzzer, and PC Webcam.
Programming: C++ (Arduino IDE) for sensor monitoring, Python for automation.
APIs: Telegram Bot API for real-time mobile notifications.

Device Perimeter: Creates a precise laser tripwire around my PC or phone to detect any physical reaching or movement in that zone.

Intruder Capture: Upon detecting a breach, the Python script instantly activates the webcam to take a photo of the person at my desk.

Mobile Alerts: Sends the "Intrusion Detected" message along with the photo directly to my Telegram app.

Silent/Active Mode: Includes a buzzer for immediate deterrence or a silent mode to just log the intruder's photo.
