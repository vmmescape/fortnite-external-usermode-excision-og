#pragma once 
#include "engine.hpp"

auto uengine::utilities::in_screen(uengine::fvector2d bone ) -> bool
{
	
	ADVANCED_PRINT();
	if (bone.x > 0 && bone.x < 1920 && bone.y > 0 && bone.y < 1080) {
		return true;
	}
	else 
		return false;
}

auto uengine::utilities::is_shotable(uengine::fvector lur, uengine::fvector wl) -> bool
{
	
	ADVANCED_PRINT();
	if ( lur.x >= wl.x - 20 && lur.x <= wl.x + 20 && lur.y >= wl.y - 20 && lur.y <= wl.y + 20 && lur.z >= wl.z - 30 && lur.z <= wl.z + 30 ) 
		return true;
	else 
		return false;
}

auto uengine::utilities::get_cross_distance( double x1, double y1, double x2, double y2 ) -> double
{
	
	ADVANCED_PRINT();
	return sqrtf( powf( ( x2 - x1 ), 2 ) + uemath::powf_( ( y2 - y1 ), 2 ) );
}


