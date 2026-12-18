# Arduino Distance Plotter

An ultrasonic proximity sensor built with an Arduino Uno. It shows the
distance on an LCD, sounds a buzzer when an object comes closer than
10 cm, and streams the readings to a laptop where a Python script plots
them live and saves them to a CSV file.


## Parts
- Arduino Uno
- HC-SR04 ultrasonic sensor
- 16x2 LCD (HD44780, 4-bit mode) with a potentiometer for contrast
- Buzzer

## How it works
1. The Arduino sends a pulse with the HC-SR04 and measures the echo time
   to calculate distance (up to about 50 cm).
2. The LCD shows the distance, and the buzzer sounds below 10 cm.
3. Each reading is sent over USB as `time_ms,distance_cm`.
4. `plot_distance.py` reads these lines using pyserial, draws a live
   graph with matplotlib, and saves everything to `distance_log.csv`.

## Pin connections
- LCD: RS 12, E 11, D4 5, D5 4, D6 3, D7 2
- HC-SR04: TRIG 9, ECHO 10
- Buzzer: pin 8

## Run it
1. Upload the sketch to the Arduino (9600 baud).
2. Install the libraries: `python -m pip install pyserial matplotlib`
3. Set `PORT` in `plot_distance.py` to your Arduino's port (for example COM9).
4. Close the Arduino Serial Monitor, then run `python plot_distance.py`.

## Notes
Parts of the code were written with the help of AI tools, and I tested
and modified them myself.
