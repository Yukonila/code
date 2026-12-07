import serial

# 换成你 socat 的第一个端口
ser = serial.Serial('/dev/pts/3', 9600)

print("从站已启动，等待主站请求...")

while True:
    if ser.in_waiting > 0:
        req = ser.read(ser.in_waiting)
        print(f"主站请求: {req.hex(' ')}")
        
        # 简单判断：只要发来功能码 0x03，就固定回两个寄存器 0x1234 和 0x5678
        if len(req) >= 4 and req[1] == 0x03:
            # 构造回复帧
            # 地址 01, 功能码 03, 字节数 04, 数据 12 34 56 78
            payload = bytes([0x01, 0x03, 0x04, 0x12, 0x34, 0x56, 0x78])
            
            # 计算 CRC16
            crc = 0xFFFF
            for b in payload:
                crc ^= b
                for _ in range(8):
                    if crc & 1:
                        crc = (crc >> 1) ^ 0xA001
                    else:
                        crc >>= 1
            
            # Modbus RTU 发送时 CRC 是低字节在前
            resp = payload + bytes([crc & 0xFF, crc >> 8])
            ser.write(resp)
            print(f"发送回复: {resp.hex(' ')}")