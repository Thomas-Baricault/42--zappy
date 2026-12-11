from socket import AF_INET, SOCK_STREAM, socket, timeout
from sys import argv, stderr


client = socket(AF_INET, SOCK_STREAM)
buffer = ""

try:
    run = True
    client.connect((
        "127.0.0.1",
        7373 if len(argv) == 1 else int(argv[1])
    ))
    while run:
        client.settimeout(0.5)
        while run:
            try:
                message = client.recv(1024)
                if not message:
                    print("[Connection closed]", file=stderr)
                    run = False
                else:
                    buffer += message.decode("utf-8")
            except timeout:
                break
        if run:
            while True:
                i = buffer.find('\n')
                if i == -1:
                    break
                print("server:", buffer[:i])
                buffer = buffer[i + 1:]
            message = input("\nclient: ")
            client.sendall(f"{message}\n".encode("utf-8"))
except ConnectionRefusedError:
    print("[Connection failed]", file=stderr)
except KeyboardInterrupt:
    print("[Interrupted]", file=stderr)
