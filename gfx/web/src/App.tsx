import {useState} from 'react';
import {TrantorScene} from './components/TrantorScene';

export function App() {
	const [selectedTile, setSelectedTile] = useState<{x: number; y: number} | null>(null);

	return (
		<div className="relative w-screen h-screen bg-slate-950 text-slate-100 select-none font-sans overflow-hidden">
		{/* Scène 3D Three.js en arrière-plan */}
		<TrantorScene mapWidth={10} mapHeight={10} onSelectTile={setSelectedTile} />

		{/* HUD Haut-Gauche */}
		<div className="absolute top-4 left-4 pointer-events-none bg-slate-900/80 backdrop-blur-md border border-slate-700/60 rounded-xl p-4 shadow-xl">
			<h1 className="text-lg font-bold text-emerald-400 tracking-wide">ZAPPY // TRANTOR 3D</h1>
			<p className="text-xs text-slate-400 mt-1">Clic gauche : sélectionner • Glisser : orbiter • Molette : zoom</p>
		</div>

		{/* HUD Bas-Droite : Case sélectionnée */}
		{selectedTile && (
			<div className="absolute bottom-4 right-4 w-64 bg-slate-900/85 backdrop-blur-md border border-emerald-500/40 rounded-xl p-4 shadow-xl">
			<div className="flex justify-between items-center border-b border-slate-800 pb-2 mb-2">
				<span className="text-sm font-semibold text-emerald-400">Case ({selectedTile.x}, {selectedTile.y})</span>
				{/* <button onClick={() => setSelectedTile(null)} className="text-xs text-slate-400 hover:text-white cursor-pointer">✕</button> */}
			</div>
				<ul className="text-xs space-y-1 text-slate-300">
					<li>Nourriture : 0</li>
					<li>Linemate : 0</li>
					<li>Deraumere : 0</li>
					<li>Sibur : 0</li>
					<li>Mendiane : 0</li>
					<li>Phiras : 0</li>
					<li>Thystame : 0</li>
				</ul>
			</div>
		)}
		</div>
	);
}

export default App;