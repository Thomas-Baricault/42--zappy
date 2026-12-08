import {useEffect, useRef} from 'react';
import * as THREE from 'three';
import {OrbitControls} from 'three/examples/jsm/controls/OrbitControls.js';
import {SVGRenderer} from 'three/examples/jsm/renderers/SVGRenderer.js';

interface TrantorSceneProps {
	mapWidth: number;
	mapHeight: number;
	onSelectTile: (coords: { x: number; y: number } | null) => void;
}

export function TrantorScene({ mapWidth, mapHeight, onSelectTile }: TrantorSceneProps) {
	const containerRef = useRef<HTMLDivElement | null>(null);

	useEffect(() => {
		const container = containerRef.current;
		if (!container)
			return;

		// 1. Scène et Caméra
		const scene = new THREE.Scene();
		scene.background = new THREE.Color(0x090d16);

		const camera = new THREE.PerspectiveCamera(50, container.clientWidth / container.clientHeight, 0.1, 200);
		camera.position.set(mapWidth * 0.8, Math.max(mapWidth, mapHeight) * 1.1, mapHeight * 1.1);

		// 2. Renderer CPU (SVG) — Zéro WebGL requis
		const renderer = new SVGRenderer();
		renderer.setSize(container.clientWidth, container.clientHeight);
		renderer.setQuality('high');
		renderer.domElement.style.display = 'block';
		container.appendChild(renderer.domElement);

		// 3. Contrôles de caméra
		const controls = new OrbitControls(camera, renderer.domElement);
		controls.enableDamping = true;
		controls.dampingFactor = 0.08;
		controls.maxPolarAngle = Math.PI / 2.1;

		// 4. Lumières (MeshLambertMaterial réagit aux lumières dans SVGRenderer)
		const ambientLight = new THREE.AmbientLight(0xffffff, 0.7);
		scene.add(ambientLight);

		const dirLight = new THREE.DirectionalLight(0x7dd3fc, 1.2);
		dirLight.position.set(15, 25, 15);
		scene.add(dirLight);

		// 5. Création du plateau de jeu low-poly (2 triangles par face -> très léger pour le CPU)
		const tileMeshes: THREE.Mesh[] = [];
		// PlaneGeometry est encore plus léger qu'un BoxGeometry (2 triangles par case au lieu de 12 !)
		const tileGeo = new THREE.PlaneGeometry(0.92, 0.92);
		tileGeo.rotateX(-Math.PI / 2);

		const matEven = new THREE.MeshLambertMaterial({color: 0x1e293b, side: THREE.DoubleSide});
		const matOdd = new THREE.MeshLambertMaterial({color: 0x172033, side: THREE.DoubleSide});
		const matSelected = new THREE.MeshLambertMaterial({
			color: 0x10b981,
			emissive: 0x059669,
			side: THREE.DoubleSide,
		});

		const offsetX = (mapWidth - 1) / 2;
		const offsetZ = (mapHeight - 1) / 2;

		for (let y = 0; y < mapHeight; y++)
		{
			for (let x = 0; x < mapWidth; x++)
			{
				const isEven = (x + y) % 2 === 0;
				const tile = new THREE.Mesh(tileGeo, isEven ? matEven : matOdd);
				tile.position.set(x - offsetX, 0, y - offsetZ);
				tile.userData = { gridX: x, gridY: y, defaultMat: isEven ? matEven : matOdd };
				scene.add(tile);
				tileMeshes.push(tile);
			}
		}

		// Exemple d'un joueur et d'une ressource low-poly pour tester le volume 3D
		const playerGeo = new THREE.ConeGeometry(0.28, 0.8, 5); // 5 faces seulement
		const playerMat = new THREE.MeshLambertMaterial({ color: 0xf43f5e });
		const demoPlayer = new THREE.Mesh(playerGeo, playerMat);
		demoPlayer.position.set(0 - offsetX, 0.4, 0 - offsetZ);
		scene.add(demoPlayer);

		const stoneGeo = new THREE.OctahedronGeometry(0.18, 0); // 8 triangles seulement
		const stoneMat = new THREE.MeshLambertMaterial({ color: 0x38bdf8 });
		const demoStone = new THREE.Mesh(stoneGeo, stoneMat);
		demoStone.position.set(2 - offsetX, 0.2, 3 - offsetZ);
		scene.add(demoStone);

		// 6. Raycaster pour le clic sur une case
		const raycaster = new THREE.Raycaster();
		const pointer = new THREE.Vector2();
		let currentSelected: THREE.Mesh | null = null;
		let pointerDownPos = {x: 0, y: 0};

		const onPointerDown = (e: PointerEvent) => {pointerDownPos = {x: e.clientX, y: e.clientY};};

		const onPointerUp = (e: PointerEvent) => {
		const dist = Math.hypot(e.clientX - pointerDownPos.x, e.clientY - pointerDownPos.y);
		if (dist > 5)
			return;

		const rect = renderer.domElement.getBoundingClientRect();
		pointer.x = ((e.clientX - rect.left) / rect.width) * 2 - 1;
		pointer.y = -((e.clientY - rect.top) / rect.height) * 2 + 1;

		raycaster.setFromCamera(pointer, camera);
		const intersects = raycaster.intersectObjects(tileMeshes);

		if (currentSelected)
		{
			currentSelected.material = currentSelected.userData.defaultMat;
			currentSelected = null;
		}

		if (intersects.length > 0)
		{
			const hit = intersects[0].object as THREE.Mesh;
			hit.material = matSelected;
			currentSelected = hit;
			onSelectTile({x: hit.userData.gridX, y: hit.userData.gridY});
		} else {
			onSelectTile(null);
		}
		};

		renderer.domElement.addEventListener('pointerdown', onPointerDown);
		renderer.domElement.addEventListener('pointerup', onPointerUp);

		// 7. Redimensionnement
		const onResize = () => {
			if (!container)
				return;
			camera.aspect = container.clientWidth / container.clientHeight;
			camera.updateProjectionMatrix();
			renderer.setSize(container.clientWidth, container.clientHeight);
		};
		window.addEventListener('resize', onResize);

		// 8. Boucle de rendu
		let animId: number;
		const animate = () => {
			animId = requestAnimationFrame(animate);
			demoStone.rotation.y += 0.02;
			controls.update();
			renderer.render(scene, camera);
		};
		animate();

		return () => {
			cancelAnimationFrame(animId);
			window.removeEventListener('resize', onResize);
			renderer.domElement.removeEventListener('pointerdown', onPointerDown);
			renderer.domElement.removeEventListener('pointerup', onPointerUp);
			if (renderer.domElement.parentNode === container) {
				container.removeChild(renderer.domElement);
			}
		};
	}, [mapWidth, mapHeight, onSelectTile]);

	return <div ref={containerRef} className="absolute inset-0 w-full h-full bg-[#090d16]" />;
}
