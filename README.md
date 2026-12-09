# Jolt Physics for O3DE

This repo is a standalone gem which adds [Jolt](https://github.com/jrouwe/JoltPhysics) as a physics backend to the Open 3D Engine. It uses O3DE AzPhysics interface and targets comparable functionality with the existing PhysX gems. The goal is to maintain API compatibility between PhysX and Jolt as much as possible.

This project is in active development and may at times not compile.

### Status summary:
Refactoring debug draw code to display all colliders using one common Get triangles call instead of separating mesh and primitive shapes where it makes sense. mesh colliders work but don't predictably scale non-uniformly. Mesh colliders lay groundwork for terrain, water, and soft bodies.

## Current project status
### Initial Release Goals:
- [x] Collision layer and group filtering
- [x] Basic shape colliders
- [x] Physics materials
- [x] Static rigid bodies
- [x] Dynamic/kinematic rigid bodies
- [ ] Character controllers (basic, and advanced)
- [ ] Heightfield collider (partially complete)
- [x] Mesh collider (some issues with debug draw and non-union scaling)
### Future Release Goals:
- [ ] Custom ConvexHull collider
- [ ] Soft bodies (cloth as replacement for NVCloth)
- [ ] Joints
- [ ] Vehicle systems (motors, wheels, controller)
- [ ] Water
