#include "logging.h"
using namespace std;

logging::~logging()
{
	stream.rdbuf(old_buf);
}

void logging::redirect(ostream& dest)
{
	stream.rdbuf(dest.rdbuf());
}