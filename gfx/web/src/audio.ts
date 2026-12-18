type SfxName =
	| 'broadcast'
	| 'incantationStart'
	| 'incantationSuccess'
	| 'pickup'
	| 'death'
	| 'victory';

const SFX_COOLDOWN_MS = 120;

let muted = false;
const lastPlayedAt: Partial<Record<SfxName, number>> = {};

export function startBgm(): () => void {
	console.log('ZAPPY_AUDIO BGM_START');
	return () => {
		console.log('ZAPPY_AUDIO MUTE');
	};
}

export function setAudioMuted(nextMuted: boolean): void {
	muted = nextMuted;
	console.log(nextMuted ? 'ZAPPY_AUDIO MUTE' : 'ZAPPY_AUDIO UNMUTE');
}

export function playSfx(name: SfxName): void {
	if (muted)
		return;
	const now = Date.now();
	const previous = lastPlayedAt[name] ?? 0;
	if (now - previous < SFX_COOLDOWN_MS)
		return;
	lastPlayedAt[name] = now;
	console.log(`ZAPPY_AUDIO SFX ${name}`);
}

export function playSfxForServerMessage(line: string): void {
	const [command, ...args] = line.trim().split(/\s+/);
	switch (command) {
		case 'pbc':
			playSfx('broadcast');
			break;
		case 'pic':
			playSfx('incantationStart');
			break;
		case 'pie':
			if (args[2] === '1')
				playSfx('incantationSuccess');
			break;
		case 'pgt':
		case 'enw':
		case 'eht':
			playSfx('pickup');
			break;
		case 'pdi':
		case 'edi':
			playSfx('death');
			break;
		case 'seg':
			playSfx('victory');
			break;
		default:
			break;
	}
}
