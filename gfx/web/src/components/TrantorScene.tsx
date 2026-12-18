import {useEffect, useRef} from 'react';
import * as THREE from 'three';
import {OrbitControls} from 'three/examples/jsm/controls/OrbitControls.js';
import {SVGRenderer} from 'three/examples/jsm/renderers/SVGRenderer.js';
import type {Broadcast, Egg, Player, Tile} from '../game';

interface TrantorSceneProps {
	mapWidth: number;
	mapHeight: number;
	tiles: Record<string, Tile>;
	players: Record<number, Player>;
	eggs: Record<number, Egg>;
	broadcasts: Broadcast[];
	teams: string[];
	onSelectTile: (coords: {x: number; y: number} | null) => void;
}

interface SceneWorld {
	scene: THREE.Scene;
	camera: THREE.PerspectiveCamera;
	renderer: SVGRenderer;
	controls: OrbitControls;
	actors: THREE.Group;
	tileMeshes: THREE.Mesh[];
	offsetX: number;
	offsetZ: number;
	requestRender: () => void;
}

const resourceColors = [0xef4444, 0x67e8f9, 0xc084fc, 0xfbbf24, 0xf472b6, 0x60a5fa, 0xf87171];

function disposeGroup(group: THREE.Group) {
	group.traverse((object) => {
		if (!(object instanceof THREE.Mesh))
			return;
		object.geometry.dispose();
		const materials = Array.isArray(object.material) ? object.material : [object.material];
		materials.forEach((material) => material.dispose());
	});
	group.clear();
}

export function TrantorScene({
	mapWidth,
	mapHeight,
	tiles,
	players,
	eggs,
	broadcasts,
	teams,
	onSelectTile,
}: TrantorSceneProps) {
	const containerRef = useRef<HTMLDivElement | null>(null);
	const worldRef = useRef<SceneWorld | null>(null);

	useEffect(() => {
		const container = containerRef.current;
		if (!container)
			return;

		const scene = new THREE.Scene();
		scene.background = new THREE.Color(0x090d16);
		const camera = new THREE.PerspectiveCamera(
			48,
			container.clientWidth / Math.max(container.clientHeight, 1),
			0.1,
			500,
		);
		camera.position.set(mapWidth * 0.75, Math.max(mapWidth, mapHeight) * 1.15, mapHeight * 1.15);

		const renderer = new SVGRenderer();
		renderer.setSize(container.clientWidth, container.clientHeight);
		renderer.setQuality('high');
		renderer.domElement.style.display = 'block';
		renderer.domElement.style.width = '100%';
		renderer.domElement.style.height = '100%';
		renderer.domElement.style.touchAction = 'none';
		container.appendChild(renderer.domElement);

		const controls = new OrbitControls(camera, renderer.domElement);
		controls.enableDamping = true;
		controls.dampingFactor = 0.08;
		controls.maxPolarAngle = Math.PI / 2.05;
		controls.target.set(0, 0, 0);

		scene.add(new THREE.AmbientLight(0xffffff, 0.8));
		const sunlight = new THREE.DirectionalLight(0x99ddff, 1.1);
		sunlight.position.set(12, 24, 12);
		scene.add(sunlight);

		const tileMeshes: THREE.Mesh[] = [];
		const tileGeometry = new THREE.PlaneGeometry(0.94, 0.94);
		tileGeometry.rotateX(-Math.PI / 2);
		const offsetX = (mapWidth - 1) / 2;
		const offsetZ = (mapHeight - 1) / 2;
		for (let y = 0; y < mapHeight; y++)
		{
			for (let x = 0; x < mapWidth; x++)
			{
				const color = (x + y) % 2 === 0 ? 0x253548 : 0x1b2b3c;
				const material = new THREE.MeshLambertMaterial({color, side: THREE.DoubleSide});
				const tile = new THREE.Mesh(tileGeometry, material);
				tile.position.set(x - offsetX, 0, y - offsetZ);
				tile.userData = {gridX: x, gridY: y, defaultMaterial: material};
				scene.add(tile);
				tileMeshes.push(tile);
			}
		}

		const actors = new THREE.Group();
		scene.add(actors);

		const raycaster = new THREE.Raycaster();
		const pointer = new THREE.Vector2();
		let selectedTile: THREE.Mesh | null = null;
		let pointerDownPosition = {x: 0, y: 0};
		const onPointerDown = (event: PointerEvent) => {
			pointerDownPosition = {x: event.clientX, y: event.clientY};
		};
		const onPointerUp = (event: PointerEvent) => {
			if (Math.hypot(event.clientX - pointerDownPosition.x, event.clientY - pointerDownPosition.y) > 5)
				return;
			const rect = renderer.domElement.getBoundingClientRect();
			pointer.x = ((event.clientX - rect.left) / rect.width) * 2 - 1;
			pointer.y = -((event.clientY - rect.top) / rect.height) * 2 + 1;
			raycaster.setFromCamera(pointer, camera);
			const intersection = raycaster.intersectObjects(tileMeshes)[0];
			if (selectedTile)
			{
				(selectedTile.material as THREE.Material).dispose();
				selectedTile.material = selectedTile.userData.defaultMaterial as THREE.Material;
				selectedTile = null;
			}
			if (!intersection)
			{
				onSelectTile(null);
				scheduleRender();
				return;
			}
			selectedTile = intersection.object as THREE.Mesh;
			selectedTile.material = new THREE.MeshLambertMaterial({
				color: 0x10b981,
				emissive: 0x075c4b,
				side: THREE.DoubleSide,
			});
			onSelectTile({
				x: selectedTile.userData.gridX as number,
				y: selectedTile.userData.gridY as number,
			});
			scheduleRender();
		};
		renderer.domElement.addEventListener('pointerdown', onPointerDown);
		renderer.domElement.addEventListener('pointerup', onPointerUp);

		const onResize = () => {
			if (!container.clientWidth || !container.clientHeight)
				return;
			camera.aspect = container.clientWidth / container.clientHeight;
			camera.updateProjectionMatrix();
			renderer.setSize(container.clientWidth, container.clientHeight);
			scheduleRender();
		};
		window.addEventListener('resize', onResize);

		let animationFrame: number | null = null;
		const scheduleRender = () => {
			if (animationFrame === null)
				animationFrame = requestAnimationFrame(renderFrame);
		};
		const renderFrame = () => {
			animationFrame = null;
			controls.update();
			const now = Date.now();
			let hasActiveBroadcast = false;
			actors.children.forEach((actor) => {
				if (actor.userData.broadcastTime === undefined)
					return;
				const age = now - (actor.userData.broadcastTime as number);
				actor.visible = age < 4000;
				hasActiveBroadcast ||= actor.visible;
				const scale = 0.7 + Math.min(Math.max(age, 0), 3000) / 1800;
				actor.scale.setScalar(scale);
				const material = (actor as THREE.Mesh).material;
				if (material instanceof THREE.MeshBasicMaterial)
					material.opacity = Math.max(0, 1 - age / 4000);
			});
			renderer.render(scene, camera);
			if (hasActiveBroadcast)
				scheduleRender();
		};
		const world: SceneWorld = {
			scene,
			camera,
			renderer,
			controls,
			actors,
			tileMeshes,
			offsetX,
			offsetZ,
			requestRender: scheduleRender,
		};
		worldRef.current = world;
		controls.addEventListener('change', scheduleRender);
		scheduleRender();

		return () => {
			if (animationFrame !== null)
				cancelAnimationFrame(animationFrame);
			window.removeEventListener('resize', onResize);
			renderer.domElement.removeEventListener('pointerdown', onPointerDown);
			renderer.domElement.removeEventListener('pointerup', onPointerUp);
			controls.removeEventListener('change', scheduleRender);
			controls.dispose();
			disposeGroup(actors);
			tileMeshes.forEach((tile) => {
				tileGeometry.dispose();
				const defaultMaterial = tile.userData.defaultMaterial as THREE.Material;
				if (tile.material !== defaultMaterial)
					(tile.material as THREE.Material).dispose();
				defaultMaterial.dispose();
			});
			worldRef.current = null;
			if (renderer.domElement.parentNode === container)
				container.removeChild(renderer.domElement);
		};
	}, [mapWidth, mapHeight, onSelectTile]);

	useEffect(() => {
		const world = worldRef.current;
		if (!world)
			return;
		disposeGroup(world.actors);

		Object.values(tiles).forEach((tile) => {
			Object.values(tile.resources).forEach((count, resourceIndex) => {
				for (let index = 0; index < Math.min(count, 7); index++)
				{
					const position = {
						x: tile.x - world.offsetX - 0.33 + resourceIndex * 0.11 +
							(index % 2 === 0 ? -0.025 : 0.025),
						y: 0.01,
						z: tile.y - world.offsetZ - 0.39 + Math.floor(index / 2) * 0.06,
					};
					if (resourceIndex === 0)
					{
						const food = new THREE.Mesh(
							new THREE.SphereGeometry(0.03, 5, 3),
							new THREE.MeshLambertMaterial({color: resourceColors[resourceIndex]}),
						);
						food.position.set(position.x, position.y, position.z);
						food.renderOrder = 1;
						world.actors.add(food);
						continue;
					}

					const gem = new THREE.Mesh(
						new THREE.OctahedronGeometry(0.03, 0),
						new THREE.MeshLambertMaterial({color: resourceColors[resourceIndex]}),
					);
					gem.position.set(position.x, position.y, position.z);
					gem.renderOrder = 1;
					world.actors.add(gem);
				}
			});
		});

		Object.values(players).forEach((player) => {
			const hue = (teams.indexOf(player.team) * 137.5 + 150) % 360;
			const color = new THREE.Color().setHSL(hue / 360, 0.78, 0.62);
			const group = new THREE.Group();
			const body = new THREE.Mesh(
				new THREE.ConeGeometry(0.16, 0.38, 4),
				new THREE.MeshLambertMaterial({color}),
			);
			body.position.y = 0.26;
			body.renderOrder = 2;
			group.add(body);
			const head = new THREE.Mesh(
				new THREE.SphereGeometry(0.09, 5, 3),
				new THREE.MeshLambertMaterial({color}),
			);
			head.position.y = 0.53;
			head.renderOrder = 2;
			group.add(head);
			const directionMarker = new THREE.Mesh(
				new THREE.ConeGeometry(0.055, 0.12, 4),
				new THREE.MeshLambertMaterial({color: 0xf8fafc}),
			);
			directionMarker.rotation.x = -Math.PI / 2;
			directionMarker.position.set(0, 0.25, -0.16);
			directionMarker.renderOrder = 2;
			group.add(directionMarker);
			group.position.set(player.x - world.offsetX, 0, player.y - world.offsetZ);
			group.rotation.y = -((player.direction - 1) * Math.PI) / 2;
			world.actors.add(group);
		});

		Object.values(eggs).forEach((egg) => {
			const eggMesh = new THREE.Mesh(
				new THREE.OctahedronGeometry(0.22, 1),
				new THREE.MeshLambertMaterial({color: egg.hatched ? 0x64748b : 0xfbbf24, wireframe: true}),
			);
			eggMesh.position.set(egg.x - world.offsetX, 0.25, egg.y - world.offsetZ);
			eggMesh.renderOrder = 2;
			world.actors.add(eggMesh);
		});

		broadcasts.forEach((broadcast) => {
			const player = players[broadcast.id];
			if (!player)
				return;
			const sound = new THREE.Mesh(
				new THREE.TorusGeometry(0.48, 0.025, 4, 20),
				new THREE.MeshBasicMaterial({color: 0x67e8f9, transparent: true, opacity: 0.8}),
			);
			sound.rotation.x = -Math.PI / 2;
			sound.position.set(player.x - world.offsetX, 0.08, player.y - world.offsetZ);
			sound.renderOrder = 2;
			sound.userData.broadcastTime = broadcast.time;
			world.actors.add(sound);
		});
		world.requestRender();
	}, [tiles, players, eggs, broadcasts, teams]);

	return <div ref={containerRef} className="absolute inset-0 h-full w-full bg-[#090d16]" />;
}
