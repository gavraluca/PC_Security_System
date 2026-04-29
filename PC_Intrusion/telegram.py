import serial
import cv2
import telebot
import time
import os
from dotenv import load_dotenv

load_dotenv()

TOKEN = os.getenv("TOKEN")
CHAT_ID = os.getenv("CHAT_ID")

if not TOKEN or not CHAT_ID:
    print("ERR: Missing DATA in .env ! Check the file again...")
    exit()


bot = telebot.TeleBot(TOKEN)

try:    
    ser = serial.Serial('COM3' , 9600, timeout = 1)

    time.sleep(2)
    ser.write(b'S')
    
    print("\nSYSTEM ACTIVATED! ")

except:
    print("\nERR: Check COM port! ")

while True:
    if ser.in_waiting > 0:
        msg = ser.readline().decode('utf-8').strip()
        if msg == "TAMPERING DETECTED !":
            print("ALERT! PHOTO CAPTURE !")
            cap = cv2.VideoCapture(0)
            ret,frame = cap.read()
            if ret:
                cv2.imwrite("intruder.jpg", frame)
                with open('intruder.jpg', 'rb') as f:
                    bot.send_document(chat_id=CHAT_ID, document=f , caption = "An intruder has been detected!")
            cap.release()
            time.sleep(2)
