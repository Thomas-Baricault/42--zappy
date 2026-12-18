#!/usr/bin/env python3

import socket
import subprocess
import time
from pathlib import Path


SERVER = Path(__file__).resolve().parents[2] / "bin" / "server"
TEAM = "broadcast-test"
WIDTH = 10
HEIGHT = 10


class LineSocket:
    def __init__(self, aSocket):
        self.socket = aSocket
        self.socket.settimeout(4)
        self.buffer = ""

    def Send(self, aLine):
        self.socket.sendall((aLine + "\n").encode())

    def Read(self):
        while "\n" not in self.buffer:
            vData = self.socket.recv(4096)
            if not vData:
                raise AssertionError("Server closed a test connection unexpectedly")
            self.buffer += vData.decode()
        vLine, self.buffer = self.buffer.split("\n", 1)
        return vLine

    def Close(self):
        self.socket.close()


def Connect(aPort):
    vDeadline = time.monotonic() + 4
    while True:
        try:
            vSocket = socket.create_connection(("127.0.0.1", aPort), timeout=1)
            return LineSocket(vSocket)
        except OSError:
            if time.monotonic() >= vDeadline:
                raise
            time.sleep(0.02)


def ConnectAI(aPort, aWidth=WIDTH, aHeight=HEIGHT):
    vClient = Connect(aPort)
    if vClient.Read() != "BIENVENUE":
        raise AssertionError("AI connection did not receive the welcome line")
    vClient.Send(TEAM)
    vAvailable = int(vClient.Read())
    if vClient.Read() != f"{aWidth} {aHeight}":
        raise AssertionError("AI connection received invalid world dimensions")
    return vClient, vAvailable


def GetOrientation(aDirection):
    return {
        1: (0, -1),
        2: (1, 0),
        3: (0, 1),
        4: (-1, 0),
    }[aDirection]


def TurnRight(aDirection):
    return aDirection % 4 + 1


def TurnLeft(aDirection):
    return (aDirection + 2) % 4 + 1


def Command(aClient, aCommand):
    aClient.Send(aCommand)
    vResponse = aClient.Read()
    if vResponse != "ok":
        raise AssertionError(f"Expected 'ok' for {aCommand!r}, received {vResponse!r}")


def Face(aClient, aState, aDirection):
    while aState["direction"] != aDirection:
        vRightDistance = (aDirection - aState["direction"]) % 4
        if vRightDistance <= 2:
            Command(aClient, "droite")
            aState["direction"] = TurnRight(aState["direction"])
        else:
            Command(aClient, "gauche")
            aState["direction"] = TurnLeft(aState["direction"])


def Advance(aClient, aState):
    Command(aClient, "avance")
    vDx, vDy = GetOrientation(aState["direction"])
    aState["x"] = (aState["x"] + vDx) % WIDTH
    aState["y"] = (aState["y"] + vDy) % HEIGHT


def MoveTo(aClient, aState, aTarget):
    vEastDistance = (aTarget[0] - aState["x"]) % WIDTH
    if vEastDistance <= WIDTH // 2:
        Face(aClient, aState, 2)
        for _ in range(vEastDistance):
            Advance(aClient, aState)
    else:
        Face(aClient, aState, 4)
        for _ in range(WIDTH - vEastDistance):
            Advance(aClient, aState)

    vNorthDistance = (aState["y"] - aTarget[1]) % HEIGHT
    if vNorthDistance <= HEIGHT // 2:
        Face(aClient, aState, 1)
        for _ in range(vNorthDistance):
            Advance(aClient, aState)
    else:
        Face(aClient, aState, 3)
        for _ in range(HEIGHT - vNorthDistance):
            Advance(aClient, aState)


def ReadGraphicSnapshot(aGraphic, aWidth=WIDTH, aHeight=HEIGHT):
    vLineCount = 2 + aWidth * aHeight + 1
    for _ in range(vLineCount):
        aGraphic.Read()


def ReadPlayer(aGraphic):
    while True:
        vParts = aGraphic.Read().split()
        if vParts and vParts[0] == "pnw":
            return int(vParts[1]), {
                "x": int(vParts[2]),
                "y": int(vParts[3]),
                "direction": int(vParts[4]),
            }


def TestBroadcastDirection():
    with socket.socket() as vProbe:
        vProbe.bind(("127.0.0.1", 0))
        vPort = vProbe.getsockname()[1]

    aServerProcess = subprocess.Popen(
        [
            str(SERVER),
            "-p",
            str(vPort),
            "-x",
            str(WIDTH),
            "-y",
            str(HEIGHT),
            "-n",
            TEAM,
            "-c",
            "2",
            "-t",
            "100",
        ],
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
        text=True,
    )
    vClients = []
    try:
        vGraphic = Connect(vPort)
        vClients.append(vGraphic)
        if vGraphic.Read() != "BIENVENUE":
            raise AssertionError("Graphic connection did not receive the welcome line")
        vGraphic.Send("GRAPHIC")
        ReadGraphicSnapshot(vGraphic)

        vFirst, vFirstAvailable = ConnectAI(vPort)
        if vFirstAvailable != 1:
            raise AssertionError(f"Expected one unused team connection, got {vFirstAvailable}")
        _, vFirstState = ReadPlayer(vGraphic)
        vSecond, vSecondAvailable = ConnectAI(vPort)
        if vSecondAvailable != 0:
            raise AssertionError(f"Expected no unused team connections, got {vSecondAvailable}")
        _, vSecondState = ReadPlayer(vGraphic)
        vClients.extend((vFirst, vSecond))

        vOffsets = {
            1: (3, 0),
            2: (2, 2),
            3: (0, 3),
            4: (-2, 2),
            5: (-3, 0),
            6: (-2, -2),
            7: (0, -3),
            8: (2, -2),
        }

        def CheckDirection(aExpected, aForward, aLeft, aReceiverDirection=1):
            Face(vFirst, vFirstState, aReceiverDirection)
            vForward = GetOrientation(vFirstState["direction"])
            vLeftDirection = TurnLeft(vFirstState["direction"])
            vLeft = GetOrientation(vLeftDirection)
            vTarget = (
                (vFirstState["x"] + aForward * vForward[0] + aLeft * vLeft[0]) % WIDTH,
                (vFirstState["y"] + aForward * vForward[1] + aLeft * vLeft[1]) % HEIGHT,
            )
            MoveTo(vSecond, vSecondState, vTarget)
            vMessage = f"probe-{aExpected}-{aReceiverDirection}"
            Command(vSecond, f"broadcast {vMessage}")
            vLine = vFirst.Read()
            vExpected = f"message {aExpected},{vMessage}"
            if vLine != vExpected:
                raise AssertionError(
                    f"Expected {vExpected!r}, received {vLine!r}; "
                    f"receiver={vFirstState}, emitter={vSecondState}, target={vTarget}"
                )

        for vDirection, (vForward, vLeft) in vOffsets.items():
            CheckDirection(vDirection, vForward, vLeft)

        for vOrientation in (2, 3, 4):
            CheckDirection(1, 3, 0, vOrientation)
            CheckDirection(3, 0, 3, vOrientation)

        MoveTo(vFirst, vFirstState, (WIDTH - 1, HEIGHT - 1))
        Face(vFirst, vFirstState, 1)
        MoveTo(vSecond, vSecondState, (1, HEIGHT - 1))
        Command(vSecond, "broadcast probe-wrap")
        if vFirst.Read() != "message 7,probe-wrap":
            raise AssertionError("Broadcast direction did not use the shortest toroidal path")

        vFirst.Send("fork")
        vSecond.Send("fork")
        vForkResponses = {vFirst.Read(), vSecond.Read()}
        if vForkResponses != {"ok", "ko"}:
            raise AssertionError(f"Expected one reserved fork and one rejection, got {vForkResponses}")
        vFirst.Send("team_status")
        vStatus = vFirst.Read()
        if vStatus != "2 1 0 0":
            raise AssertionError(f"Team status did not report the single pending egg: {vStatus!r}")
    finally:
        for vClient in vClients:
            vClient.Close()
        aServerProcess.terminate()
        aServerProcess.communicate(timeout=5)


def TestIncantationKeepsItsParticipants():
    with socket.socket() as vProbe:
        vProbe.bind(("127.0.0.1", 0))
        vPort = vProbe.getsockname()[1]

    vServerProcess = subprocess.Popen(
        [
            str(SERVER),
            "-p",
            str(vPort),
            "-x",
            "1",
            "-y",
            "1",
            "-n",
            TEAM,
            "-c",
            "2",
            "-t",
            "100",
        ],
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
        text=True,
    )
    vClients = []
    try:
        vGraphic = Connect(vPort)
        vClients.append(vGraphic)
        if vGraphic.Read() != "BIENVENUE":
            raise AssertionError("Graphic connection did not receive the welcome line")
        vGraphic.Send("GRAPHIC")
        ReadGraphicSnapshot(vGraphic, 1, 1)

        vFirst, _ = ConnectAI(vPort, 1, 1)
        vSecond, _ = ConnectAI(vPort, 1, 1)
        vClients.extend((vFirst, vSecond))
        vFirstId, _ = ReadPlayer(vGraphic)
        vSecondId, vSecondState = ReadPlayer(vGraphic)

        vFirst.Send("incantation")
        if vFirst.Read() != "elevation en cours":
            raise AssertionError("First ritual did not start")
        vSecond.Send("avance")
        if vSecond.Read() != "ok":
            raise AssertionError("Participant could not move during the ritual")
        if vFirst.Read() != "niveau actuel : 2":
            raise AssertionError("First ritual did not elevate its participants")
        if vSecond.Read() != "niveau actuel : 2":
            raise AssertionError("Participant who moved during the ritual was not elevated")

        vGraphic.Send("mgn")
        if not vGraphic.Read().startswith("bct 0 0 "):
            raise AssertionError("Graphic map regeneration did not return the tile contents")
        vFirst.Send("voir")
        vVision = vFirst.Read()
        vTile = vVision[1:-1].split(",", 1)[0].split()
        if not {"linemate", "deraumere", "sibur"}.issubset(vTile):
            raise AssertionError(f"Level-2 ritual resources are missing: {vVision!r}")

        vGraphic.Send("mrz 2 1")
        vResizeResponse = vGraphic.Read()
        while vResizeResponse.split(" ", 1)[0] in {"bct", "pic", "pie", "plv", "ppo"}:
            vResizeResponse = vGraphic.Read()
        if vResizeResponse != "msz 2 1":
            raise AssertionError(f"Graphic client did not receive the resized map: {vResizeResponse!r}")
        vGraphic.Read()
        vGraphic.Read()

        Face(vSecond, vSecondState, 2)
        vFirst.Send("incantation")
        if vFirst.Read() != "elevation en cours":
            raise AssertionError("Level-2 ritual did not start")
        vSecond.Send("avance")
        if vSecond.Read() != "ok":
            raise AssertionError("Level-2 participant could not leave the ritual tile")

        vDeadline = time.monotonic() + 4
        vFirstLevel = ""
        while time.monotonic() < vDeadline:
            vFirstLevel = vFirst.Read()
            if vFirstLevel.startswith("niveau actuel :"):
                break
        if vFirstLevel != "niveau actuel : 3":
            raise AssertionError(f"Level-2 ritual failed after a participant moved: {vFirstLevel!r}")
        if vSecond.Read() != "niveau actuel : 3":
            raise AssertionError("Moved level-2 participant did not receive the elevation")
    finally:
        for vClient in vClients:
            vClient.Close()
        vServerProcess.terminate()
        vServerProcess.communicate(timeout=5)


def TestEggHatchAndConnection():
    with socket.socket() as vProbe:
        vProbe.bind(("127.0.0.1", 0))
        vPort = vProbe.getsockname()[1]

    vServerProcess = subprocess.Popen(
        [
            str(SERVER),
            "-p",
            str(vPort),
            "-x",
            str(WIDTH),
            "-y",
            str(HEIGHT),
            "-n",
            TEAM,
            "-c",
            "1",
            "-t",
            "600",
        ],
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
        text=True,
    )
    vClients = []
    try:
        vParent, vAvailable = ConnectAI(vPort)
        vClients.append(vParent)
        vParent.Send("survival_status")
        vLifeUnits = int(vParent.Read())
        if not 0 < vLifeUnits <= 1260:
            raise AssertionError(f"Expected a valid life-unit count, got {vLifeUnits}")
        if vAvailable != 0:
            raise AssertionError(f"Expected a full team before forking, got {vAvailable} slots")
        Command(vParent, "fork")
        time.sleep(1.1)

        vChild = Connect(vPort)
        vClients.append(vChild)
        if vChild.Read() != "BIENVENUE":
            raise AssertionError("Hatched-player connection did not receive the welcome line")
        vChild.Send(TEAM)
        if vChild.Read() != "0" or vChild.Read() != f"{WIDTH} {HEIGHT}":
            raise AssertionError("A client could not connect through the hatched egg")
        vChild.Send("team_status")
        vStatus = vChild.Read()
        if vStatus != "2 0 0 0":
            raise AssertionError(f"Expected the hatched player in team status, got {vStatus!r}")
    finally:
        for vClient in vClients:
            vClient.Close()
        vServerProcess.terminate()
        vServerProcess.communicate(timeout=5)


def Main():
    if not SERVER.is_file():
        raise SystemExit("Build the server first with `make -C server`.")

    TestBroadcastDirection()
    TestIncantationKeepsItsParticipants()
    TestEggHatchAndConnection()
    print("All server broadcast and fork integration tests passed.")


if __name__ == "__main__":
    Main()
