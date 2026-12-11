export const resourceNames = [
	'nourriture',
	'linemate',
	'deraumere',
	'sibur',
	'mendiane',
	'phiras',
	'thystame',
] as const;

export type ResourceName = typeof resourceNames[number];

export interface Tile {
	x: number;
	y: number;
	resources: Record<ResourceName, number>;
}

export interface Player {
	id: number;
	x: number;
	y: number;
	direction: number;
	level: number;
	team: string;
	inventory: Record<ResourceName, number>;
}

export interface Egg {
	id: number;
	x: number;
	y: number;
	parentId: number;
	hatched: boolean;
}

export interface Broadcast {
	id: number;
	message: string;
	time: number;
}

export interface GameState {
	width: number;
	height: number;
	tiles: Record<string, Tile>;
	players: Record<number, Player>;
	eggs: Record<number, Egg>;
	teams: string[];
	timeUnit: number | null;
	winner: string | null;
	feed: string[];
	broadcasts: Broadcast[];
}

export const emptyGame: GameState = {
	width: 10,
	height: 10,
	tiles: {},
	players: {},
	eggs: {},
	teams: [],
	timeUnit: null,
	winner: null,
	feed: [],
	broadcasts: [],
};

const resourceRecord = (values: number[]): Record<ResourceName, number> =>
	Object.fromEntries(resourceNames.map((name, index) => [name, values[index] ?? 0])) as Record<ResourceName, number>;

const tileKey = (x: number, y: number) => `${x},${y}`;

function updateTile(
	tiles: Record<string, Tile>,
	x: number,
	y: number,
	values: number[],
): Record<string, Tile> {
	return {
		...tiles,
		[tileKey(x, y)]: {x, y, resources: resourceRecord(values)},
	};
}

function appendFeed(feed: string[], entry: string): string[] {
	return [entry, ...feed].slice(0, 8);
}

export function applyServerMessage(state: GameState, line: string): GameState {
	const [command, ...args] = line.trim().split(/\s+/);
	switch (command) {
		case 'msz': {
			const [width, height] = args.map(Number);
			if (args.length !== 2 || !Number.isInteger(width) || !Number.isInteger(height) || width < 1 || height < 1)
				return state;
			return {...state, width, height, tiles: {}};
		}
		case 'sgt': {
			const timeUnit = Number(args[0]);
			return args.length === 1 && Number.isInteger(timeUnit) && timeUnit > 0 ? {...state, timeUnit} : state;
		}
		case 'bct': {
			const [x, y, ...resources] = args.map(Number);
			if (!Number.isInteger(x) || !Number.isInteger(y) || x < 0 || y < 0 ||
				x >= state.width || y >= state.height || resources.length !== resourceNames.length ||
				!resources.every((count) => Number.isInteger(count) && count >= 0))
				return state;
			return {...state, tiles: updateTile(state.tiles, x, y, resources)};
		}
		case 'tna': {
			const team = args.join(' ');
			return team && !state.teams.includes(team) ? {...state, teams: [...state.teams, team]} : state;
		}
		case 'pnw': {
			const [id, x, y, direction, level] = args.slice(0, 5).map(Number);
			const team = args.slice(5).join(' ');
			if (args.length < 6 || ![id, x, y, direction, level].every(Number.isInteger) ||
				id < 0 || x < 0 || y < 0 || direction < 1 || direction > 4 ||
				level < 1 || level > 8 || !team)
				return state;
			const player: Player = {
				id, x, y, direction, level, team,
				inventory: resourceRecord([]),
			};
			return {
				...state,
				players: {...state.players, [id]: player},
				teams: state.teams.includes(team) ? state.teams : [...state.teams, team],
			};
		}
		case 'ppo': {
			const [id, x, y, direction] = args.map(Number);
			const player = state.players[id];
			if (args.length !== 4 || !player || ![id, x, y, direction].every(Number.isInteger) ||
				x < 0 || y < 0 || direction < 1 || direction > 4)
				return state;
			return {...state, players: {...state.players, [id]: {...player, x, y, direction}}};
		}
		case 'plv': {
			const [id, level] = args.map(Number);
			const player = state.players[id];
			if (args.length !== 2 || !player || !Number.isInteger(level) || level < 1 || level > 8)
				return state;
			return {...state, players: {...state.players, [id]: {...player, level}}};
		}
		case 'pin': {
			const [id, x, y, ...inventory] = args.map(Number);
			const player = state.players[id];
			if (args.length !== 10 || !player || ![id, x, y, ...inventory].every(Number.isInteger) ||
				x < 0 || y < 0 || inventory.some((count) => count < 0))
				return state;
			return {
				...state,
				players: {
					...state.players,
					[id]: {...player, x, y, inventory: resourceRecord(inventory)},
				},
			};
		}
		case 'pdi': {
			if (args.length !== 1 || !Number.isInteger(Number(args[0])))
				return state;
			const players = {...state.players};
			delete players[Number(args[0])];
			return {...state, players};
		}
		case 'enw': {
			const [id, parentId, x, y] = args.map(Number);
			if (args.length !== 4 || ![id, parentId, x, y].every(Number.isInteger) ||
				id < 0 || parentId < 0 || x < 0 || y < 0)
				return state;
			return {...state, eggs: {...state.eggs, [id]: {id, parentId, x, y, hatched: false}}};
		}
		case 'eht': {
			const id = Number(args[0]);
			const egg = state.eggs[id];
			return args.length === 1 && egg ? {...state, eggs: {...state.eggs, [id]: {...egg, hatched: true}}} : state;
		}
		case 'ebo':
		case 'edi': {
			if (args.length !== 1 || !Number.isInteger(Number(args[0])))
				return state;
			const eggs = {...state.eggs};
			delete eggs[Number(args[0])];
			return {...state, eggs};
		}
		case 'pbc': {
			const id = Number(args[0]);
			if (args.length < 1 || !Number.isInteger(id) || id < 0)
				return state;
			const message = /^pbc\s+\d+\s*(.*)$/.exec(line)?.[1] ?? '';
			const broadcast = {id, message, time: Date.now()};
			return {
				...state,
				broadcasts: [...state.broadcasts, broadcast].slice(-8),
				feed: appendFeed(state.feed, `Player ${id}: ${message}`),
			};
		}
		case 'pic': {
			const [x, y, level] = args.slice(0, 3).map(Number);
			if (args.length < 3 || ![x, y, level, ...args.slice(3).map(Number)].every(Number.isInteger))
				return state;
			return {...state, feed: appendFeed(state.feed, `Incantation at (${x}, ${y}), level ${level}`)};
		}
		case 'pie': {
			if (args.length !== 3 || !Number.isInteger(Number(args[0])) ||
				!Number.isInteger(Number(args[1])) || !['0', '1'].includes(args[2]))
				return state;
			return {...state, feed: appendFeed(state.feed, `Incantation at (${args[0]}, ${args[1]}): ${args[2]}`)};
		}
		case 'pex':
			if (args.length !== 1 || !Number.isInteger(Number(args[0])))
				return state;
			return {...state, feed: appendFeed(state.feed, `Player ${args[0]} expelled nearby players`)};
		case 'pfk':
			if (args.length !== 1 || !Number.isInteger(Number(args[0])))
				return state;
			return {...state, feed: appendFeed(state.feed, `Player ${args[0]} started laying an egg`)};
		case 'pgt':
			if (args.length !== 2 || !Number.isInteger(Number(args[0])) ||
				!Number.isInteger(Number(args[1])) || Number(args[1]) < 0 || Number(args[1]) >= resourceNames.length)
				return state;
			return {...state, feed: appendFeed(state.feed, `Player ${args[0]} picked up ${resourceNames[Number(args[1])] ?? 'a resource'}`)};
		case 'pdr':
			if (args.length !== 2 || !Number.isInteger(Number(args[0])) ||
				!Number.isInteger(Number(args[1])) || Number(args[1]) < 0 || Number(args[1]) >= resourceNames.length)
				return state;
			return {...state, feed: appendFeed(state.feed, `Player ${args[0]} dropped ${resourceNames[Number(args[1])] ?? 'a resource'}`)};
		case 'seg':
			return {...state, winner: args.join(' '), feed: appendFeed(state.feed, `Victory: ${args.join(' ')}`)};
		case 'smg':
			return {...state, feed: appendFeed(state.feed, args.join(' '))};
		case 'suc':
			return {...state, feed: appendFeed(state.feed, 'Server rejected an unknown monitor command.')};
		case 'sbp':
			return {...state, feed: appendFeed(state.feed, 'Server rejected monitor command parameters.')};
		default:
			return state;
	}
}

export function getTile(state: GameState, x: number, y: number): Tile {
	return state.tiles[tileKey(x, y)] ?? {x, y, resources: resourceRecord([])};
}
