#include "logging.h"

logging::~logging()
{
	stream.rdbuf(old_buf);
}

void logging::redirect(ostream& dest)
{
	stream.rdbuf(dest.rdbuf());
}