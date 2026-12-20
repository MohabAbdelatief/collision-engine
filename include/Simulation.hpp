//
//  Simulation.hpp
//  collision_engine
//
//  Created by Mohab Abdelatief on 20/12/2026.
//

#ifndef Simulation_hpp
#define Simulation_hpp

#include "Shapes.hpp" // Circle
#include <stdio.h>
#include <vector>
void generateRandomCircles(std::vector<Circle> &circles, size_t amount);
void updateCirclePositions(std::vector<Circle> &circles);

#endif /* Simulation_hpp */
