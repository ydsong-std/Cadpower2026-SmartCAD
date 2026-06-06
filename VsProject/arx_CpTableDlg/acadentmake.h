#ifndef __ACADENTMAKE_19981008_H
#define __ACADENTMAKE_19981008_H

BOOL MakePolyRect(ads_point lt, ads_point rb, double width);
BOOL MakePolyLine(ads_point spt, ads_point ept, double width);
BOOL MakeLine(ads_point spt, ads_point ept);
BOOL MakeVertex(ads_point p, double width);

#endif