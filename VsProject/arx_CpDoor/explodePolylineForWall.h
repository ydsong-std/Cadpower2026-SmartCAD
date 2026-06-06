#ifndef __EXPLODEPOLYLINEFORWALL_H
#define __EXPLODEPOLYLINEFORWALL_H

void explodePolylineForWall(const ads_point spt, const ads_point ept);
BOOL getWallEntities(const ads_point spt, const ads_point ept, 
					 const TCHAR option[4], ads_name& ssname);	

#endif