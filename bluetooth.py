# --- Wireless 3D Sprite Control (Full Version) ---
# Requirements: pip install vpython pyserial

from vpython import sphere, vector, color, rate
import serial
import random

# --- Connect to HC-05 ---
ser = serial.Serial('COM5', 9600, timeout=1)  # Change COM port as needed

# --- Create 3D scene ---
sprite = sphere(pos=vector(0, 0, 0), radius=1, color=color.cyan, make_trail=True)
print("Connected to HC-05. Move joystick to control 3D sprite.")

# Movement scaling
speed = 0.05

# Main control loop
while True:
    data = ser.readline().decode().strip()
    if not data:
        continue

    try:
        # Receive x, y, z, button
        x, y, z, b = map(int, data.split(","))
        
        # Update position (invert y for natural up/down)
        sprite.pos.x += x * speed * 0.01
        sprite.pos.y -= y * speed * 0.01
        sprite.pos.z += z * speed * 0.01

        # If button pressed, change color randomly
        if b == 0:  # active LOW
            sprite.color = vector(random.random(), random.random(), random.random())
            sprite.pos = vector(0, 0, 0)  # reset to center

        rate(50)
    except ValueError:
        continue
