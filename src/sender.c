
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdint.h>
#include <termios.h>

#include "uart_packet.h"

int main(void)
{
    int serial_port;
    char *port = "/dev/pts/2";

    serial_port = open(port, O_WRONLY | O_NOCTTY);

    if (serial_port < 0)
    {
        perror("Error opening serial port");
        return 1;
    }

    struct termios tty;

    if (tcgetattr(serial_port, &tty) != 0)
    {
        perror("tcgetattr failed");
        close(serial_port);
        return 1;
    }

    cfsetispeed(&tty, B9600);
    cfsetospeed(&tty, B9600);

    tty.c_cflag &= ~PARENB;
    tty.c_cflag &= ~CSTOPB;
    tty.c_cflag &= ~CSIZE;
    tty.c_cflag |= CS8;
    tty.c_cflag |= CREAD | CLOCAL;

    tty.c_lflag &= ~(ICANON | ECHO | ECHOE | ISIG);
    tty.c_iflag &= ~(IXON | IXOFF | IXANY);
    tty.c_oflag &= ~OPOST;

    if (tcsetattr(serial_port, TCSANOW, &tty) != 0)
    {
        perror("tcsetattr failed");
        close(serial_port);
        return 1;
    }

    // Application payload
    uint8_t payload[] = {0x10, 0x20};

    // Buffer for complete packet
    uint8_t packet[259];

    // Construct UART packet
    size_t packet_length = build_packet(
        CMD_SEND_DATA,
        payload,
        sizeof(payload),
        packet,
        sizeof(packet)
    );

    if (packet_length == 0)
    {
        printf("Packet construction failed!\n");
        close(serial_port);
        return 1;
    }

    printf("Sending UART Packet: ");

    for (size_t i = 0; i < packet_length; i++)
    {
        printf("%02X ", packet[i]);
    }

    printf("\n");

    // Transmit binary packet
    size_t sent = 0;

    while (sent < packet_length)
    {
        ssize_t n = write(
            serial_port,
            packet + sent,
            packet_length - sent
        );

        if (n <= 0)
        {
            perror("UART transmission failed");
            close(serial_port);
            return 1;
        }

        sent += (size_t)n;
    }

    printf("Packet transmitted successfully!\n");

    close(serial_port);

    return 0;
}
