from socket import AF_INET, SOCK_STREAM, socket, timeout
from sys import stderr


client = socket(AF_INET, SOCK_STREAM)

try:
    run = True
    client.connect(("127.0.0.1", 7373))
    while run:
        client.settimeout(0.5)
        while run:
            try:
                message = client.recv(1024)
                if not message:
                    print("[Connection closed]", file=stderr)
                    run = False
                else:
                    print("server:", message.decode("utf-8"), end="")
            except timeout:
                break
        if run:
            message = input("\nclient: ")
            client.sendall(f"{message}\n".encode("utf-8"))
except ConnectionRefusedError:
    print("[Connection failed]", file=stderr)
except KeyboardInterrupt:
    print("[Interrupted]", file=stderr)
