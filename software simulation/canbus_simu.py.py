import threading, time, random, queue, datetime

# Shared CAN Bus
CAN_BUS = queue.Queue()

# Utility to print with timestamp
def log(msg):
    t = datetime.datetime.now().strftime("%H:%M:%S.%f")[:-3]
    print(f"[{t}] {msg}")

# Node A: Light Sensor
def node_a():
    while True:
        light = random.randint(0, 255)
        CAN_BUS.put({"id": 0x100, "data": [light], "src": "A"})
        log(f"Node A → Sent Light={light}")
        time.sleep(1.0)

# Node B: Temperature Sensor
def node_b():
    while True:
        temp = random.randint(20, 40)
        CAN_BUS.put({"id": 0x110, "data": [temp], "src": "B"})
        log(f"Node B → Sent Temp={temp}°C")
        time.sleep(1.5)

# Node C: Fan Controller
def node_c():
    while True:
        if not CAN_BUS.empty():
            msg = CAN_BUS.get()
            if msg["id"] == 0x110:  # listens to temp
                temp = msg["data"][0]
                fan = "ON" if temp > 30 else "OFF"
                log(f"Node C ← Temp={temp}°C → Fan {fan}")
        time.sleep(0.1)

# Node D: Auto Light Controller
def node_d():
    while True:
        if not CAN_BUS.empty():
            msg = CAN_BUS.get()
            if msg["id"] == 0x100:  # listens to light
                light = msg["data"][0]
                led = "ON" if light < 100 else "OFF"
                log(f"Node D ← Light={light} → LED {led}")
        time.sleep(0.1)

# Node E: Logger (sees all frames)
def node_e():
    while True:
        if not CAN_BUS.empty():
            msg = CAN_BUS.queue[0]  # peek, don't consume
            log(f"Node E Logged Frame: ID={hex(msg['id'])} Src={msg['src']} Data={msg['data']}")
        time.sleep(0.5)

# Arbitration (sort frames by ID before delivering)
def arbitration_manager():
    while True:
        if CAN_BUS.qsize() > 1:
            all_msgs = list(CAN_BUS.queue)
            CAN_BUS.queue.clear()
            all_msgs.sort(key=lambda m: m["id"])  # lower ID wins
            for m in all_msgs:
                CAN_BUS.put(m)
        time.sleep(0.05)

threads = [
    threading.Thread(target=node_a),
    threading.Thread(target=node_b),
    threading.Thread(target=node_c),
    threading.Thread(target=node_d),
    threading.Thread(target=node_e),
    threading.Thread(target=arbitration_manager),
]

for t in threads:
    t.daemon = True
    t.start()

# Run simulation for 20 seconds
time.sleep(20)
log("=== Simulation ended ===")
