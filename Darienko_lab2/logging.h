#pragma once
#include <iostream>
using namespace std;
class logging
{
	ostream& stream;
	streambuf* const old_buf;
public:
	logging(ostream& src)
		:old_buf(src.rdbuf()), stream(src)
	{
	}
	~logging();
	void redirect(ostream&);
};