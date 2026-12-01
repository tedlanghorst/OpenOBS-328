# Drives the board through the GUI's own SerialCommunicator and VCNL4010 panel.
import sys, time, tkinter as tk
sys.path.insert(0, "/Users/theodorelanghorst/Github/OpenOBS-PyGUI/src")
from util.serial_comm import SerialCommunicator
from sensors import make_sensor_obj
root = tk.Tk(); root.withdraw()
panel = make_sensor_obj("VCNL4020", root)
state = {"headers": None, "sensor": None, "errors": [], "msgs": []}
def log(msg, just="left", tag=None):
    if tag == "error": state["errors"].append(msg)
def on_sentence(s):
    parts = s.split(","); state["msgs"].append(s)
    if parts[0] == "OPENOBS": com.send_serial_message("OPENOBS")
    elif parts[0] == "SENSOR":
        state["sensor"] = parts[1].strip()
        words = WORDS
        com.send_serial_message(f"SET,{int(time.time())},0,0," + ",".join(words))
    elif parts[0] == "HEADERS": state["headers"] = parts[1:]
WORDS = panel.get_settings_words()
com = SerialCommunicator(log, on_sentence)
com.open_connection("/dev/cu.usbserial-10")
time.sleep(8)
rows = []
while not com.data_queue.empty():
    p = com.data_queue.get().split(",")
    rows.append({k: float(v) for k, v in zip(state["headers"], p[1:])})
com.close_connection()
print("messages:", state["msgs"]); print("errors:", state["errors"])
print("sensor announced:", state["sensor"], "words sent:", WORDS)
print(len(rows), "rows parsed; last:", rows[-1])
root.destroy()
