import sys, time, serial
sys.path.insert(0, "/Users/theodorelanghorst/Github/OpenOBS-PyGUI/src")
from util.xor_checksum import calculate_checksum
def send(p, s): p.write(f"${s}*{calculate_checksum(s)}\r\n".encode())
def run(words, secs=12):
    p = serial.Serial("/dev/cu.usbserial-10", 250000, timeout=0.05)
    p.dtr = False; time.sleep(0.1); p.reset_input_buffer(); p.dtr = True
    t0=time.time(); allb=b""; sent=0; tlast=0
    while time.time()-t0 < secs:
        d=p.read(512); allb+=d
        if d: tlast=time.time()-t0
        if b"OPENOBS," in allb and sent==0: send(p,"OPENOBS"); sent=1
        if b"SENSOR" in allb and sent==1: send(p,f"SET,{int(time.time())},0,0,{words}"); sent=2
    p.close()
    lines=[l.strip() for l in allb.decode("ascii","ignore").split("\n") if l.strip()]
    rows=[l.split(",") for l in lines if l.startswith("DATA")]
    hdr=[l.split(",")[1:] for l in lines if l.startswith("HEADERS")]
    print(f"=== SET words {words}: {len(rows)} rows, last byte {tlast:.1f}s of {secs}s")
    print("   other:", [l for l in lines if not l.startswith(("DATA","HEADERS"))])
    if hdr:
        h=hdr[0]; print(f"   {len(h)} headers: {h[:4]} ... {h[18:22]} ... {h[-4:]}")
    full=[r for r in rows if hdr and len(r)-1==len(hdr[0])]
    print(f"   rows matching header width: {len(full)} of {len(rows)}")
    if len(full)>=2:
        r=dict(zip(hdr[0], full[-1][1:]))
        print("   last row ambient A:", [r[k] for k in hdr[0] if k.startswith("A")])
        print("   last row backsc. B:", [r[k] for k in hdr[0] if k.startswith("B")])
        print("   tail:", {k:r[k] for k in hdr[0][-3:]}, "millis", full[0][2], "->", full[-1][2])
for w in sys.argv[1:]: run(w); time.sleep(0.3)
