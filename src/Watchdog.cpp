#include "Watchdog.h"

bool expired(int milliseconds)
{
    if (milliseconds >= 500)
    {
        return true;
    }
    else
    {
        return false;
    }
}