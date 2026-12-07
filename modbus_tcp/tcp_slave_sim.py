import socket
import random  # 新增：用于生成模拟波动数据

server = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
server.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
server.bind(('127.0.0.1', 1502))
server.listen(1)
print("Modbus TCP 模拟从站已启动，等待连接...")

conn, addr = server.accept()
print(f"主站已连接: {addr}")

while True:
    try:
        data = conn.recv(1024)
        if not data: break
        print(f"收到主站请求: {data.hex(' ')}")
        
        if len(data) >= 12 and data[7] == 0x03: # 功能码是 03
            tid1, tid2 = data[0], data[1]
            
            # 模拟真实传感器数据，生成 4000 到 6000 之间的随机数
            val1 = random.randint(4000, 6000) 
            val2 = random.randint(0, 100)
            
            # 把整数拆成高字节和低字节
            v1_high = (val1 >> 8) & 0xFF
            v1_low = val1 & 0xFF
            v2_high = (val2 >> 8) & 0xFF
            v2_low = val2 & 0xFF
            
            mbap = bytes([tid1, tid2, 0x00, 0x00, 0x00, 0x07, data[6]])
            
            # 将拆分后的高低字节填入 PDU
            pdu = bytes([0x03, 0x04, v1_high, v1_low, v2_high, v2_low])
            
            response = mbap + pdu
            conn.sendall(response)
            print(f"发送回复: {response.hex(' ')}   (解析出的值: {val1})")
    except Exception as e:
        print("连接断开", e)
        break