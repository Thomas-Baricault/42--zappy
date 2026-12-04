import {useState} from 'react';

export function App() {
  const [selectedTile, setSelectedTile] = useState<{ x: number; y: number } | null>({ x: 3, y: 7 });

  return (
    <div className="relative w-screen h-screen bg-slate-950 text-slate-100 select-none font-sans">
      {/* Zone réservée au futur Canvas Three.js */}
      <div className="absolute inset-0 flex items-center justify-center text-slate-600 text-xl">
        [Zone Canvas 3D Three.js]
      </div>

      {/* HUD Haut-Gauche : Infos de partie */}
      <div className="absolute top-4 left-4 bg-slate-900/80 backdrop-blur-md border border-slate-700/60 rounded-xl p-4 shadow-xl">
        <h1 className="text-lg font-bold text-emerald-400 tracking-wide">ZAPPY // TRANTOR</h1>
        <p className="text-xs text-slate-400 mt-1">Stack : React + TS + Tailwind</p>
      </div>

      {/* HUD Bas-Droite : Case sélectionnée (exigé par le sujet) */}
      {selectedTile && (
        <div className="absolute bottom-4 right-4 w-64 bg-slate-900/80 backdrop-blur-md border border-slate-700/60 rounded-xl p-4 shadow-xl">
          <div className="flex justify-between items-center border-b border-slate-800 pb-2 mb-2">
            <span className="text-sm font-semibold text-amber-400">
              Case ({selectedTile.x}, {selectedTile.y})
            </span>
            <button
              onClick={() => setSelectedTile(null)}
              className="text-xs text-slate-400 hover:text-white cursor-pointer"
            >
              ✕
            </button>
          </div>
          <ul className="text-xs space-y-1 text-slate-300">
            <li>Nourriture : 2</li>
            <li>Linemate : 1</li>
            <li>Sibur : 0</li>
          </ul>
        </div>
      )}
    </div>
  );
}

export default App;
