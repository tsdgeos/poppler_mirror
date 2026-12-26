//========================================================================
//
// date-info-test.cc
//
// Tests the conversion between time_t and PDF dates in a time zone with
// summer time.
//
// This file is licensed under the GPLv2 or later
//
//========================================================================

#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <string>

#include "DateInfo.h"

static bool check(time_t time, const std::string &expected)
{
    const std::string date = timeToDateString(&time)->toStr();
    if (date != expected) {
        fprintf(stderr, "Expected %s, got %s\n", expected.c_str(), date.c_str());
        return false;
    }

    const time_t parsed = dateStringToTime(date);
    if (parsed != time) {
        fprintf(stderr, "%s: expected %lld, got %lld\n", date.c_str(), static_cast<long long>(time), static_cast<long long>(parsed));
        return false;
    }
    return true;
}

int main()
{
#ifdef _WIN32
    _putenv_s("TZ", "CET-1CEST");
    _tzset();
#else
    setenv("TZ", "CET-1CEST", 1);
    tzset();
#endif

    const bool winter = check(1578418496, "D:20200107183456+01'00'");
    const bool summer = check(1596818096, "D:20200807183456+02'00'");

    return winter && summer ? 0 : 1;
}
