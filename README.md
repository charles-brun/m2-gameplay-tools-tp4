# Boids Flock Simulation (UE 5.5)

Spawn boids all around a cube grid with a random speed and direction. When they are about to leave the cube, they appear to the other side.
They will slowly adapt to each other to mimic a flock behaviour.

## How to use

Controls are default blank UE project's (camera moving with WASD and mouse).
A BP_Swarm object containing the cube grid spawning 1000 boids is already in the scene.

The BP_Swarm properties can be tweaked to adjust the boids behaviour, the grid size and the boids number.

Each behaviour (alignment, cohesion and separation) has a perception radius associated and a weight.
The weight increases the forces applied to the boid from a specific behaviour.

## Evolutions

The Grid3D object should be used to divide the cube with chunks. This would greatly improve performances by cutting the boids individual parsing to their chunks neighbours only.

Object avoidance should be implemented. This would permit adding walls to the cube and remove the infinite wrapping, also making the simulation more interesting with obstacles within the cube.
