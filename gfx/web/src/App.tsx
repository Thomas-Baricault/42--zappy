import {useCallback, useEffect, useMemo, useState} from 'react';
import type {FormEvent} from 'react';
import {TrantorScene} from './components/TrantorScene';
import {applyServerMessage, emptyGame, getTile} from './game';

export function App() {
	const [selectedTile, setSelectedTile] = useState<{x: number; y: number} | null>(null);
	const [selectedPlayerId, setSelectedPlayerId] = useState<number | null>(null);
	const [game, setGame] = useState(emptyGame);
	const [status, setStatus] = useState('Waiting for native server connection...');
	const [connected, setConnected] = useState(false);
	const [timeValue, setTimeValue] = useState('1');

	useEffect(() => {
		const onLine = (event: Event) => {
			const line = (event as CustomEvent<string>).detail;
			setGame((previous) => applyServerMessage(previous, line));
		};
		const onStatus = (event: Event) => {
			const message = (event as CustomEvent<string>).detail;
			setStatus(message);
			if (message.startsWith('Connected to'))
				setConnected(true);
			else if (message.startsWith('Connection lost') || message.startsWith('Failed to send'))
				setConnected(false);
		};
		window.addEventListener('zappy:line', onLine);
		window.addEventListener('zappy:status', onStatus);
		console.log('ZAPPY_READY');
		return () => {
			window.removeEventListener('zappy:line', onLine);
			window.removeEventListener('zappy:status', onStatus);
		};
	}, []);

	const selectedCell = selectedTile ? getTile(game, selectedTile.x, selectedTile.y) : null;
	const selectedPlayer = selectedPlayerId === null ? null : game.players[selectedPlayerId] ?? null;
	const teamScores = useMemo(() => game.teams.map((team) => ({
		team,
		players: Object.values(game.players).filter((player) => player.team === team),
	})).sort((left, right) =>
		right.players.filter((player) => player.level >= 8).length - left.players.filter((player) => player.level >= 8).length ||
		right.players.reduce((sum, player) => sum + player.level, 0) - left.players.reduce((sum, player) => sum + player.level, 0),
	), [game.teams, game.players]);

	useEffect(() => {
		if (game.timeUnit !== null)
			setTimeValue(String(game.timeUnit));
	}, [game.timeUnit]);

	const sendMonitorCommand = (command: string) => {
		if (connected)
			console.log(`ZAPPY_COMMAND ${command}`);
	};

	const selectTile = useCallback((coords: {x: number; y: number} | null) => {
		setSelectedTile(coords);
		setSelectedPlayerId(null);
		if (coords && connected)
			console.log(`ZAPPY_COMMAND bct ${coords.x} ${coords.y}`);
	}, [connected]);

	const inspectPlayer = (playerId: number) => {
		setSelectedPlayerId(playerId);
		sendMonitorCommand(`ppo ${playerId}`);
		sendMonitorCommand(`plv ${playerId}`);
		sendMonitorCommand(`pin ${playerId}`);
	};

	const refreshWorld = () => {
		sendMonitorCommand('msz');
		sendMonitorCommand('mct');
		sendMonitorCommand('tna');
		sendMonitorCommand('sgt');
	};

	const updateTime = (event: FormEvent<HTMLFormElement>) => {
		event.preventDefault();
		const timeUnit = Number(timeValue);
		if (Number.isInteger(timeUnit) && timeUnit > 0)
			sendMonitorCommand(`sst ${timeUnit}`);
	};

	return (
		<div className="relative h-screen w-screen overflow-hidden bg-slate-950 font-sans text-slate-100">
			<TrantorScene
				mapWidth={game.width}
				mapHeight={game.height}
				tiles={game.tiles}
				players={game.players}
				eggs={game.eggs}
				broadcasts={game.broadcasts}
				teams={game.teams}
				onSelectTile={selectTile}
			/>

			<header className="absolute left-4 right-4 top-4 z-10 flex flex-wrap items-center justify-between gap-3 rounded-xl border border-slate-700/70 bg-slate-950/90 p-3 shadow-xl backdrop-blur">
				<div className="min-w-40">
					<h1 className="text-lg font-bold tracking-widest text-emerald-300">ZAPPY <span className="text-slate-400">// TRANTOR</span></h1>
					<p className="text-xs text-slate-400">{game.width} × {game.height} · {Object.keys(game.players).length} players · {game.timeUnit === null ? 'time —' : `1/${game.timeUnit}s`}</p>
				</div>
				<div className="flex flex-wrap items-center gap-2">
					<button className="rounded-md border border-slate-600 px-3 py-2 text-sm text-slate-300 hover:bg-slate-800 disabled:cursor-not-allowed disabled:opacity-40" type="button" onClick={refreshWorld} disabled={!connected}>Refresh world</button>
					<form className="flex items-center gap-2" onSubmit={updateTime}>
						<label className="sr-only" htmlFor="server-time">Time unit</label>
						<input id="server-time" className="w-20 rounded-md border border-slate-700 bg-slate-900 px-3 py-2 text-sm outline-none focus:border-emerald-400" type="number" min="1" step="1" value={timeValue} onChange={(event) => setTimeValue(event.target.value)} aria-label="Time unit" />
						<button className="rounded-md border border-slate-600 px-3 py-2 text-sm text-slate-300 hover:bg-slate-800 disabled:cursor-not-allowed disabled:opacity-40" type="submit" disabled={!connected}>Set speed</button>
					</form>
				</div>
				<p className="w-full text-xs text-slate-400 sm:w-auto"><span className={`mr-2 inline-block h-2 w-2 rounded-full ${connected ? 'bg-emerald-400' : 'bg-amber-400'}`} />{status}</p>
			</header>

			<aside className="absolute bottom-4 right-4 top-28 z-10 flex w-72 flex-col gap-3 overflow-y-auto rounded-xl border border-slate-700/70 bg-slate-950/90 p-4 shadow-xl backdrop-blur">
				{game.winner && <div className="rounded-lg border border-amber-400/40 bg-amber-300/10 p-3 text-sm font-bold text-amber-200">🏆 Winner: {game.winner}</div>}
				<section>
					<h2 className="mb-2 text-xs font-bold uppercase tracking-widest text-slate-400">Teams · progress</h2>
					{teamScores.length === 0 ?
						<p className="text-sm text-slate-500">Waiting for the server snapshot…</p> :
						<ol className="space-y-2">
							{teamScores.map(({team, players}) => {
								const totalLevels = players.reduce((sum, player) => sum + player.level, 0);
								const colorIndex = game.teams.indexOf(team);
								return <li className="rounded-lg border border-slate-800 bg-slate-900/80 p-3" key={team}>
									<div className="flex items-center justify-between gap-2">
										<span className="truncate text-sm font-semibold" style={{color: `hsl(${(colorIndex * 137.5 + 150) % 360} 75% 68%)`}}>{team}</span>
										<span className="text-xs text-slate-400">{players.length} players</span>
									</div>
									<div className="mt-1 flex justify-between text-xs text-slate-400">
										<span>Level score {totalLevels}</span>
										<span>{players.filter((player) => player.level >= 8).length}/6 max level</span>
									</div>
								</li>;
							})}
						</ol>}
				</section>

				<section className="border-t border-slate-800 pt-3">
					<h2 className="mb-2 text-xs font-bold uppercase tracking-widest text-slate-400">Recent activity</h2>
					{game.feed.length === 0 ? <p className="text-sm text-slate-500">No activity yet.</p> :
						<ul className="space-y-2">{game.feed.map((entry, index) => <li className="border-l-2 border-cyan-400/70 pl-2 text-xs text-slate-300" key={`${entry}-${index}`}>{entry}</li>)}</ul>}
				</section>

				{selectedCell && <section className="border-t border-slate-800 pt-3">
					<h2 className="mb-2 text-xs font-bold uppercase tracking-widest text-emerald-300">Tile ({selectedCell.x}, {selectedCell.y})</h2>
					<ul className="grid grid-cols-2 gap-1 text-xs text-slate-300">
						{Object.entries(selectedCell.resources).map(([name, count]) => <li className="flex justify-between gap-2" key={name}><span className="capitalize">{name}</span><b>{count}</b></li>)}
					</ul>
					{Object.values(game.players).some((player) => player.x === selectedCell.x && player.y === selectedCell.y) &&
						<div className="mt-3 space-y-1 border-t border-slate-800 pt-2">
							{Object.values(game.players).filter((player) => player.x === selectedCell.x && player.y === selectedCell.y).map((player) =>
								<div className="flex items-center justify-between gap-2" key={player.id}>
									<p className="text-xs text-slate-300">#{player.id} · {player.team} · L{player.level}</p>
									<button className="text-xs text-cyan-300 hover:text-cyan-100 disabled:opacity-40" type="button" onClick={() => inspectPlayer(player.id)} disabled={!connected}>Inspect</button>
								</div>,
							)}
						</div>}
				</section>}
				{selectedPlayer && <section className="border-t border-slate-800 pt-3">
					<h2 className="mb-2 text-xs font-bold uppercase tracking-widest text-emerald-300">Player #{selectedPlayer.id}</h2>
					<p className="mb-2 text-xs text-slate-300">{selectedPlayer.team} · level {selectedPlayer.level} · ({selectedPlayer.x}, {selectedPlayer.y})</p>
					<ul className="grid grid-cols-2 gap-1 text-xs text-slate-300">
						{Object.entries(selectedPlayer.inventory).map(([name, count]) => <li className="flex justify-between gap-2" key={name}><span className="capitalize">{name}</span><b>{count}</b></li>)}
					</ul>
				</section>}
				<p className="mt-auto border-t border-slate-800 pt-3 text-[11px] text-slate-500">Click a tile · drag to orbit · scroll to zoom</p>
			</aside>
		</div>
	);
}

export default App;