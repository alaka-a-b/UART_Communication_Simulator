
START_BYTE = 0xAA

CMD_PING = 0x01
CMD_GET_STATUS = 0x02
CMD_SET_LED = 0x03
CMD_SEND_DATA = 0x04

RESP_ACK = 0x80
RESP_NACK = 0x81
RESP_STATUS = 0x82
RESP_DATA = 0x83


def xor_checksum(data):
    checksum = 0

    for byte in data:
        checksum ^= byte

    return checksum


def build_packet(command_id, payload=None):
    if payload is None:
        payload = []

    if not 0 <= command_id <= 0xFF:
        raise ValueError("Command ID must be one byte")

    if len(payload) > 255:
        raise ValueError("Payload too large")

    if any(not isinstance(b, int) or not 0 <= b <= 255
           for b in payload):
        raise ValueError("Payload bytes must be between 0 and 255")

    packet = [
        command_id,
        len(payload),
        *payload
    ]

    checksum = xor_checksum(packet)

    return bytes([START_BYTE] + packet + [checksum])


# Test packet construction
packet = build_packet(CMD_SEND_DATA, [0x10, 0x20])

print("UART Packet:", packet.hex(" ").upper())
