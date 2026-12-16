#!/usr/bin/env python3
"""Envía un archivo .tft a una pantalla Nextion por el adaptador USB-serie, en Linux, sin Windows.

Usa solo la biblioteca estándar de Python (no necesita pyserial).

    python3 nextion_enviar.py /dev/ttyUSB0 --verificar            # solo le pregunta a la pantalla qué modelo es
    python3 nextion_enviar.py /dev/ttyUSB0 detector.tft --modelo NX4832K035

Conexiones del adaptador (CP2102): +5V, GND, RXD al TX de la pantalla (azul), TXD al RX de la pantalla (amarillo).
Sin tarjeta microSD en la pantalla: si hay tarjeta, al encender intenta actualizarse desde ella.
El número de serie que devuelve la pantalla no se muestra.
"""
import argparse
import os
import select
import sys
import termios
import time

END = b"\xff\xff\xff"
BAUDS = {
    9600: termios.B9600, 19200: termios.B19200, 38400: termios.B38400, 57600: termios.B57600,
    115200: termios.B115200, 230400: termios.B230400, 460800: termios.B460800, 921600: termios.B921600,
}
CHUNK = 4096


def configure(fd, baud):
    a = termios.tcgetattr(fd)
    a[0] = 0
    a[1] = 0
    a[2] = termios.CS8 | termios.CREAD | termios.CLOCAL
    a[3] = 0
    a[4] = a[5] = BAUDS[baud]
    a[6][termios.VMIN] = 0
    a[6][termios.VTIME] = 0
    termios.tcsetattr(fd, termios.TCSANOW, a)
    termios.tcflush(fd, termios.TCIOFLUSH)


def write_all(fd, data):
    while data:
        n = os.write(fd, data)
        data = data[n:]


def read_for(fd, seconds, stop_at=None):
    deadline = time.time() + seconds
    data = b""
    while time.time() < deadline:
        ready, _, _ = select.select([fd], [], [], max(0.0, deadline - time.time()))
        if ready:
            data += os.read(fd, 4096)
            if stop_at is not None and stop_at in data:
                break
    return data


def connect(fd):
    """Busca la velocidad de la pantalla y devuelve (baudios, campos de la respuesta comok)."""
    for baud in (9600, 115200, 19200, 38400, 57600, 230400, 460800, 921600):
        configure(fd, baud)
        write_all(fd, b"DRAKJHSUYDGBNCJHGJKSHBDN" + END)
        time.sleep(0.05)
        write_all(fd, END + b"connect" + END)
        reply = read_for(fd, 1.0 if baud == 9600 else 0.5, stop_at=b"comok")
        reply += read_for(fd, 0.3)
        if b"comok" in reply:
            text = reply.split(b"comok", 1)[1].split(END, 1)[0].strip()
            return baud, text.decode("latin-1").split(",")
    return None, None


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("puerto", help="el puerto del adaptador, por ejemplo /dev/ttyUSB0")
    p.add_argument("tft", nargs="?", help="el archivo .tft que quieres enviar")
    p.add_argument("--verificar", action="store_true", help="solo muestra el modelo de la pantalla")
    p.add_argument("--modelo", help="el modelo esperado (por ejemplo NX4832K035); si no coincide, no envía")
    p.add_argument("--baud", type=int, default=115200, help="velocidad del envío (por defecto 115200)")
    a = p.parse_args()

    fd = os.open(a.puerto, os.O_RDWR | os.O_NOCTTY)
    baud, fields = connect(fd)
    if baud is None:
        sys.exit("La pantalla no respondió. Revisa los 4 hilos (RXD con el azul, TXD con el amarillo) "
                 "y que no tenga tarjeta.")
    model = fields[2] if len(fields) > 2 else "?"
    memory = fields[6] if len(fields) > 6 else "?"
    print(f"Pantalla encontrada a {baud} baudios: modelo {model}, memoria {memory} bytes.")
    if a.verificar or not a.tft:
        return
    if a.modelo and not model.upper().startswith(a.modelo.upper()):
        sys.exit(f"El archivo es para {a.modelo}, pero la pantalla es {model}. No lo envío.")

    with open(a.tft, "rb") as f:
        data = f.read()
    size = len(data)
    print(f"Enviando {os.path.basename(a.tft)} ({size} bytes) a {a.baud} baudios…")
    write_all(fd, f"whmi-wri {size},{a.baud},0".encode() + END)
    time.sleep(0.1)
    configure(fd, a.baud)
    if b"\x05" not in read_for(fd, 5.0, stop_at=b"\x05"):
        sys.exit("La pantalla no aceptó el envío (no llegó la confirmación 0x05).")

    sent = 0
    last = -1
    start = time.time()
    while sent < size:
        write_all(fd, data[sent:sent + CHUNK])
        sent += min(CHUNK, size - sent)
        if b"\x05" not in read_for(fd, 10.0, stop_at=b"\x05"):
            sys.exit(f"Se detuvo a los {sent} bytes: la pantalla dejó de confirmar. Vuelve a ejecutar el comando.")
        pct = sent * 100 // size
        if pct // 10 != last // 10:
            print(f"  {pct}%", flush=True)
            last = pct
    print(f"Listo en {time.time() - start:.0f} s. La pantalla se reinicia sola con el programa nuevo.")


if __name__ == "__main__":
    main()
