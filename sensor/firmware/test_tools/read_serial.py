import serial, time
p = serial.Serial("/dev/cu.usbserial-10", 250000, timeout=0.2); t=time.time(); b=b""
while time.time()-t < 6: b += p.read(256)
p.close(); print(b.decode("ascii","ignore"))
