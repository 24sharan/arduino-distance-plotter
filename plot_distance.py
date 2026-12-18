import csv
import time
from collections import deque

import serial
import matplotlib.pyplot as plt

PORT = "COM9"       # the port your Arduino is on
BAUD = 9600         # must match Serial.begin(9600) in the Arduino sketch
MAX_POINTS = 100    # how many recent readings to show on the graph

# --- Connect to the Arduino ---
try:
    ser = serial.Serial(PORT, BAUD, timeout=1)
except serial.SerialException as e:
    print("Could not open", PORT)
    print("Close the Arduino Serial Monitor, check the port, and try again.")
    print("Details:", e)
    raise SystemExit

time.sleep(2)  # the Uno restarts when the port opens, so give it a moment

# --- Storage for the graph ---
times = deque(maxlen=MAX_POINTS)
dists = deque(maxlen=MAX_POINTS)

# --- Set up the live graph ---
plt.ion()
fig, ax = plt.subplots()
line, = ax.plot([], [])
ax.set_xlabel("Time (s)")
ax.set_ylabel("Distance (cm)")
ax.set_title("Live distance from ultrasonic sensor")
ax.set_ylim(0, 55)

# --- Main loop: read, save, plot ---
with open("distance_log.csv", "w", newline="") as f:
    writer = csv.writer(f)
    writer.writerow(["time_ms", "distance_cm"])
    print("Logging started. Close the graph window to stop.")

    while plt.fignum_exists(fig.number):
        raw = ser.readline().decode(errors="ignore").strip()

        try:
            ms_text, cm_text = raw.split(",")
            ms = float(ms_text)
            cm = float(cm_text)
        except ValueError:
            plt.pause(0.01)   # ignore incomplete or blank lines
            continue

        writer.writerow([ms, cm])
        times.append(ms / 1000)
        dists.append(cm)

        line.set_data(times, dists)
        ax.set_xlim(times[0], times[-1] + 1)
        plt.pause(0.01)

ser.close()
print("Done. Readings saved in distance_log.csv")