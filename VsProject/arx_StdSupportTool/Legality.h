#pragma once

class CLegality
{
public:
	CLegality();
	~CLegality();

	void         CreateSheet();
	void         ModifySheet();
    bool         Draw(CString layerName);
	bool         Check(CString layerName);
	bool         RemoveAttribute();
private:
};
