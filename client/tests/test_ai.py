#!/usr/bin/env python3

import socket
import subprocess
from pathlib import Path


CLIENT = Path(__file__).resolve().parents[2] / "bin" / "client"
TEAM = "test-team"


class FakeServer:
    def __init__(self):
        self.listener = socket.socket()
        self.listener.bind(("127.0.0.1", 0))
        self.listener.listen(1)
        self.process = subprocess.Popen(
            [
                str(CLIENT),
                "-n",
                TEAM,
                "-p",
                str(self.listener.getsockname()[1]),
            ],
            stdout=subprocess.PIPE,
            stderr=subprocess.PIPE,
            text=True,
        )
        self.connection, _ = self.listener.accept()
        self.connection.settimeout(4)
        self.stream = self.connection.makefile("rwb", buffering=0)

        self.Send(b"BIENVENUE\n")
        self.Expect("test-team")
        self.Send(b"5\n10 10\n")
        self.Expect("inventaire", "voir", "connect_nbr", "team_status", "survival_status")

    def Send(self, aData):
        self.connection.sendall(aData)

    def Expect(self, *aCommands):
        for vCommand in aCommands:
            vActual = self.ReadLine()
            if vActual == "survival_status" and vCommand != "survival_status":
                self.Send(b"1260\n")
                vActual = self.ReadLine()
            if vActual != vCommand:
                raise AssertionError(f"Expected {vCommand!r}, received {vActual!r}")

    def ExpectPrefix(self, aPrefix):
        vActual = self.ReadLine()
        while vActual == "survival_status":
            self.Send(b"1260\n")
            vActual = self.ReadLine()
        if not vActual.startswith(aPrefix):
            raise AssertionError(f"Expected a line starting with {aPrefix!r}, received {vActual!r}")
        return vActual

    def ReadLine(self):
        vLine = self.stream.readline()
        if not vLine:
            raise AssertionError("Client disconnected while waiting for a command")
        return vLine.decode().rstrip("\n")

    def Finish(self):
        self.Send(b"mort\n")
        self.connection.close()
        self.listener.close()
        vOutput, vError = self.process.communicate(timeout=5)
        if self.process.returncode != 0:
            raise AssertionError(
                f"Client exited with {self.process.returncode}: {vError}\n{vOutput}"
            )
        return vOutput

    def Abort(self):
        self.Send(b"mort\n")
        self.connection.close()
        self.listener.close()
        vOutput, vError = self.process.communicate(timeout=5)
        print(vOutput)
        print(vError)


def TestRitualAndTargetNavigation():
    vServer = FakeServer()
    vServer.Send(b"{}\n{linemate, , , }\n0\n1 0 0 5\n1260\n")
    vServer.Expect("incantation")
    vServer.Send(b"elevation en cours\nniveau actuel : 2\n")
    vServer.Expect("voir")
    vServer.Send(b"{, deraumere, , }\n")
    vBroadcast = vServer.ExpectPrefix("broadcast ZAPPY|PLAYER|test-team|2|")
    if not vBroadcast.endswith("|0"):
        raise AssertionError(f"Unprepared player must announce its level without claiming readiness: {vBroadcast!r}")
    vServer.Send(b"ok\n")

    vPlan = ("gauche", "avance", "droite", "avance")
    for vIndex, vCommand in enumerate(vPlan):
        if vIndex + 1 == len(vPlan):
            vServer.Expect(vCommand, "voir")
            vServer.Send(b"ok\n{, deraumere, , }\n")
        else:
            vServer.Expect(vCommand)
            vServer.Send(b"ok\n")

    vOutput = vServer.Finish()
    if "Reached level 2" not in vOutput:
        raise AssertionError("Client did not record its level-2 elevation")


def TestLevelSignalFilteringAndCohortGathering():
    vServer = FakeServer()
    vServer.Send(b"{linemate 1, deraumere 1, sibur 1}\n{linemate, , , }\n0\n1 0 0 5\n1260\n")
    vServer.Expect("incantation")
    vServer.Send(b"elevation en cours\nniveau actuel : 2\n")
    vServer.Expect("voir")
    vTile = b"{linemate deraumere sibur player, , , }\n"

    vServer.Send(vTile)
    vServer.ExpectPrefix("broadcast ZAPPY|PLAYER|test-team|2|")
    vServer.Send(b"ok\n")
    vServer.Expect("voir")
    vServer.Send(
        b"message 0,ZAPPY|PLAYER|test-team|3|peer-c|1\n"
        b"message 1,ZAPPY|PLAYER|other-team|2|peer-a|1\n"
        b"message 1,ZAPPY|PLAYER|test-team|2|peer-b|1\n" +
        vTile
    )
    vServer.Expect("voir")
    vServer.Send(b"message 0,ZAPPY|PLAYER|test-team|2|peer-b|1\n" + vTile)
    vServer.ExpectPrefix("broadcast ZAPPY|PLAYER|test-team|2|")
    vServer.Send(b"ok\n")
    vServer.Expect("voir")
    vServer.Send(
        b"message 0,ZAPPY|PLAYER|test-team|2|peer-a|1\n"
        b"{linemate deraumere sibur player player, , , }\n"
    )
    vServer.Expect("incantation")
    vServer.Send(b"elevation en cours\nniveau actuel : 3\n")
    vServer.Expect("voir")
    vOutput = vServer.Finish()
    if "Reached level 3" not in vOutput:
        raise AssertionError("Ready same-level teammate did not enable the ritual")


def TestGatherResourcesAlongsidePeers():
    vServer = FakeServer()
    vServer.Send(b"{}\n{linemate, , , }\n0\n1 0 0 5\n1260\n")
    vServer.Expect("incantation")
    vServer.Send(b"elevation en cours\nniveau actuel : 2\n")
    vServer.Expect("voir")

    vServer.Send(b"{linemate player, , , }\n")
    vServer.Expect("prend linemate", "inventaire", "voir")
    vServer.Send(b"ok\n{linemate 1}\n{player, , , }\n")
    vServer.Finish()


def TestGatherWaitIsBounded():
    vServer = FakeServer()
    vServer.Send(b"{}\n{linemate, , , }\n0\n1 0 0 5\n1260\n")
    vServer.Expect("incantation")
    vServer.Send(b"elevation en cours\nniveau actuel : 2\n")
    vServer.Expect("voir")

    vServer.Send(b"{player, , , }\n")
    vServer.ExpectPrefix("broadcast ZAPPY|PLAYER|test-team|2|")
    vServer.Send(b"ok\n")
    vServer.Expect("voir")

    for vIndex in range(4):
        vServer.Send(b"{player, , , }\n")
        if vIndex in (1, 3):
            vServer.ExpectPrefix("broadcast ZAPPY|PLAYER|test-team|2|")
            vServer.Send(b"ok\n")
        vServer.Expect("voir")

    vServer.Send(b"{player, , , }\n")
    vServer.Expect("avance", "voir")
    vServer.Send(b"ok\n{player, , , }\n")
    vServer.Finish()


def TestRendezvousDirections():
    vDirectionActions = {
        1: ("avance",),
        2: ("avance",),
        3: ("gauche", "avance"),
        4: ("gauche", "avance"),
        5: ("gauche", "gauche", "avance"),
        6: ("droite", "avance"),
        7: ("droite", "avance"),
        8: ("avance",),
    }

    for vDirection, vActions in vDirectionActions.items():
        vServer = FakeServer()
        try:
            vServer.Send(b"{linemate 1, deraumere 1, sibur 1}\n{linemate, , , }\n0\n1 0 0 5\n1260\n")
            vServer.Expect("incantation")
            vServer.Send(b"elevation en cours\nniveau actuel : 2\n")
            vServer.Expect("voir")
            vServer.Send(b"{ , , , }\n")
            vServer.ExpectPrefix("broadcast ZAPPY|PLAYER|test-team|2|")
            vServer.Send(b"ok\n")
            vServer.Expect("voir")
            vServer.Send(f"message {vDirection},ZAPPY|PLAYER|test-team|2|!|1\n".encode())
            vServer.Send(b"{ , , , }\n")
            vServer.ExpectPrefix("broadcast ZAPPY|PLAYER|test-team|2|")
            vServer.Send(b"ok\n")
            for vIndex, vAction in enumerate(vActions):
                vActual = vServer.ReadLine()
                while vActual in ("survival_status",) or vActual.startswith("broadcast ZAPPY|PLAYER|"):
                    if vActual == "survival_status":
                        vServer.Send(b"1260\n")
                    else:
                        vServer.Send(b"ok\n")
                    vActual = vServer.ReadLine()
                if vActual != vAction:
                    raise AssertionError(f"Expected {vAction!r}, received {vActual!r}")
                if vIndex + 1 == len(vActions):
                    vServer.Expect("voir")
                    vServer.Send(b"ok\n{ , , , }\n")
                else:
                    vServer.Send(b"ok\n")
            vServer.Finish()
        except Exception:
            vServer.Abort()
            raise


def TestRendezvousLeaderBeacon():
    vServer = FakeServer()
    vServer.Send(b"{linemate 1, deraumere 1, sibur 1}\n{linemate, , , }\n0\n1 0 0 5\n1260\n")
    vServer.Expect("incantation")
    vServer.Send(b"elevation en cours\nniveau actuel : 2\n")
    vServer.Expect("voir")
    vServer.Send(b"{ , , , }\n")
    vServer.ExpectPrefix("broadcast ZAPPY|PLAYER|test-team|2|")
    vServer.Send(b"ok\n")
    vServer.Expect("voir")

    vServer.Send(b"message 1,ZAPPY|PLAYER|test-team|2|~|1\n")
    vServer.Send(b"{ , , , }\n")
    vServer.Expect("voir")
    vServer.Send(b"{ , , , }\n")

    vServer.ExpectPrefix("broadcast ZAPPY|PLAYER|test-team|2|")
    vServer.Send(b"ok\n")
    vServer.Expect("voir")
    vServer.Finish()


def TestForkPolicy():
    vServer = FakeServer()
    vServer.Send(b"{}\n{ , , , }\n0\n1 0 0 0\n1260\n")
    vServer.Expect("fork")
    vServer.Send(b"ok\n")
    vServer.Expect("team_status")
    vServer.Send(b"1 1 0 0\n")
    vServer.Expect("avance", "voir")
    vServer.Send(b"ok\n{ , , , }\n")
    vServer.Finish()

    for vConnections, vStatus in (
        (4, b"1 0 0 4\n"),
        (0, b"6 0 0 0\n"),
        (0, b"1 1 0 0\n"),
        (0, b"1 0 1 0\n"),
    ):
        vServer = FakeServer()
        vServer.Send(b"{}\n{ , , , }\n" + str(vConnections).encode() + b"\n" + vStatus + b"1260\n")
        vServer.Expect("avance", "voir")
        vServer.Send(b"ok\n{ , , , }\n")
        vServer.Finish()


def TestProgressionThroughLevelEight():
    vResources = (
        "nourriture",
        "linemate",
        "deraumere",
        "sibur",
        "mendiane",
        "phiras",
        "thystame",
    )
    vRequirements = (
        (0, 1, 0, 0, 0, 0, 0),
        (0, 1, 1, 1, 0, 0, 0),
        (0, 2, 0, 1, 0, 2, 0),
        (0, 1, 1, 2, 0, 1, 0),
        (0, 1, 2, 1, 3, 0, 0),
        (0, 1, 2, 3, 0, 1, 0),
        (0, 2, 2, 2, 2, 2, 1),
    )
    vPlayers = (1, 2, 2, 4, 4, 6, 6)

    vServer = FakeServer()
    vServer.Send(b"{}\n{linemate, , , }\n0\n1 0 0 5\n1260\n")
    vServer.Expect("incantation")
    vServer.Send(b"elevation en cours\nniveau actuel : 2\n")
    vServer.Expect("voir")

    for vLevel in range(2, 8):
        vContents = []
        for vName, vCount in zip(vResources, vRequirements[vLevel - 1]):
            vContents.extend([vName] * vCount)
        vContents.extend(["player"] * (vPlayers[vLevel - 1] - 1))
        vTile = ("{" + " ".join(vContents) + " , , , }\n").encode()

        vSignals = "".join(
            f"message 0,ZAPPY|PLAYER|{TEAM}|{vLevel}|peer-{vLevel}-{vIndex}|1\n"
            for vIndex in range(vPlayers[vLevel - 1] - 1)
        )
        if vSignals:
            vServer.Send(vSignals.encode())
        vServer.Send(vTile)
        vServer.Expect("incantation")

        vServer.Send(f"elevation en cours\nniveau actuel : {vLevel + 1}\n".encode())
        vServer.Expect("voir")

    vServer.Send(b"{ , , , }\n")
    vServer.Expect("avance", "voir")
    vServer.Send(b"ok\n{ , , , }\nmort\n")
    vOutput = vServer.Finish()
    if "Reached level 8" not in vOutput:
        raise AssertionError("Client did not complete the simulated level progression")


def TestSurvivalPriority():
    vServer = FakeServer()
    vServer.Send(b"{}\n{linemate, , , }\n0\n1 0 0 0\n400\n")
    vServer.Expect("avance", "voir")
    vServer.Send(b"ok\n{linemate, , , }\n")
    vServer.Finish()


def TestFollowerUnsolicitedElevation():
    vServer = FakeServer()
    vServer.Send(b"{}\n{linemate, , , }\n0\n1 0 0 5\n1260\n")
    vServer.Expect("incantation")
    vServer.Send(b"elevation en cours\nniveau actuel : 2\n")
    vServer.Expect("voir")
    vServer.Send(b"{player, , , }\n")
    vServer.ExpectPrefix("broadcast ZAPPY|PLAYER|test-team|2|")
    vServer.Send(b"ok\n")
    vServer.Expect("voir")
    vServer.Send(b"niveau actuel : 3\n{ , , , }\n")
    vServer.ExpectPrefix("broadcast ZAPPY|PLAYER|test-team|3|")
    vServer.Send(b"ok\n")
    vServer.Expect("avance", "voir")
    vServer.Send(b"ok\n{ , , , }\n")
    vOutput = vServer.Finish()
    if "Reached level 3" not in vOutput:
        raise AssertionError("Follower client did not handle unsolicited elevation")


def TestStandardServerFallback():
    vServer = FakeServer()
    vServer.Send(b"{}\n{ , , , }\n0\nko\nko\n")
    vServer.Expect("avance", "voir")
    vServer.Send(b"ok\n{ , , , }\n")
    vServer.Finish()


def Main():
    if not CLIENT.is_file():
        raise SystemExit("Build the client first with `make -C client`.")

    TestRitualAndTargetNavigation()
    TestLevelSignalFilteringAndCohortGathering()
    TestGatherResourcesAlongsidePeers()
    TestGatherWaitIsBounded()
    TestRendezvousDirections()
    TestRendezvousLeaderBeacon()
    TestForkPolicy()
    TestProgressionThroughLevelEight()
    TestSurvivalPriority()
    TestFollowerUnsolicitedElevation()
    TestStandardServerFallback()
    print("All client AI integration tests passed.")


if __name__ == "__main__":
    Main()
