# imperfecta

[![Windows Build](https://github.com/aka411/imperfecta/actions/workflows/windows-build.yml/badge.svg)](https://github.com/aka411/imperfecta/actions/workflows/windows-build.yml)
[![Linux Build](https://github.com/aka411/imperfecta/actions/workflows/linux-build.yml/badge.svg)](https://github.com/aka411/imperfecta/actions/workflows/linux-build.yml)


### Specifications

 - Single threaded
 - BroadPhase -> QuadTree(Cache friendly)
 - Primitives -> AABB2D , OOBB2D, Circle
 - NarrowPhase Collision Detection -> GJK with EPA(used for OOBB2D vs OOBB2D), Analytical methods(Circle vs Circle)

 - Contraint Solver -> Projected Gauss-Seidel (PGS)
 

 ## Demo and Performance Metrics 


https://github.com/user-attachments/assets/3751a2d8-a1de-4179-b66f-3ee23536e628

https://github.com/user-attachments/assets/2a3752e4-fd8c-4076-bcb4-0c2ffd4a7fee

