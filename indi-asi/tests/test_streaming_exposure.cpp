/*
    ASI Camera streaming exposure test

    Copyright (C) 2026 Brian R. Jackson

    This library is free software; you can redistribute it and/or
    modify it under the terms of the GNU Lesser General Public
    License as published by the Free Software Foundation; either
    version 2.1 of the License, or (at your option) any later version.

    This library is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
    Lesser General Public License for more details.

    You should have received a copy of the GNU Lesser General Public
    License along with this library; if not, write to the Free Software
    Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA  02110-1301  USA
*/

// Regression test: streaming used to expose each frame for 95% of the requested
// exposure, so a 15 s stream recorded 14.25 s frames.

#include "asi_streaming.h"

#include <cstdlib>
#include <iostream>

static int failures = 0;

static void check(double seconds, long expected)
{
    const long actual = ASIStreaming::exposureMicroseconds(seconds);

    if (actual != expected)
    {
        std::cerr << "FAIL: " << seconds << " s gives " << actual << " us, expected " << expected << " us\n";
        failures++;
    }
}

int main()
{
    check(15, 15000000);
    check(1, 1000000);
    check(0.99, 990000);
    check(0.02, 20000);
    check(0.000032, 32);

    if (failures)
        return EXIT_FAILURE;

    std::cout << "All streaming exposure tests passed\n";
    return EXIT_SUCCESS;
}
