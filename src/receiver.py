
import serial

START_BYTE = 0xAA

ser = serial.Serial(
    port='/dev/pts/3',
    baudrate=9600,
    bytesize=serial.EIGHTBITS,
    parity=serial.PARITY_NONE,
    stopbits=serial.STOPBITS_ONE,
    timeout=10
)

print("Waiting for UART packet...")

# Receive 6 bytes
data = ser.read(6)

if len(data) != 6:
    print("Incomplete packet received:", data.hex(" ").upper())

else:
    print("Received:", data.hex(" ").upper())

    start = data[0]
    command_id = data[1]
    length = data[2]

    payload = data[3:3 + length]
    received_checksum = data[3 + length]

    calculated_checksum = 0

    for byte in data[1:3 + length]:
        calculated_checksum ^= byte

    print("Start byte:", hex(start).upper())
    print("Command ID:", hex(command_id).upper())
    print("Payload length:", length)
    print("Payload:", payload.hex(" ").upper())

    print("Received checksum:", hex(received_checksum).upper())
    print("Calculated checksum:", hex(calculated_checksum).upper())

    if start == START_BYTE and length == 2 and received_checksum == calculated_checksum:
        print("Checksum verification: PASS")
        print("Packet: VALID")
    else:
        print("Checksum verification: FAIL")
        print("Packet: INVALID")

ser.close()
