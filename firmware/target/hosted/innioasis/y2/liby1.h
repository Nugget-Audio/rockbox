/***************************************************************************
 * Rockbox Innioasis Y2 - InniLib Compatibility Header
 *
 * Forwards to the canonical InniLib header (innilib/include/liby1.h) so
 * Rockbox Y2 stays synchronized with InniLib 2.0 across Y1, Y2, and future
 * Innioasis players.
 ****************************************************************************/
#ifndef ROCKBOX_Y2_LIBY1_H
#define ROCKBOX_Y2_LIBY1_H

#if defined(__has_include) && __has_include("../../../../../../!nugget/main/innilib/include/liby1.h")
#include "../../../../../../!nugget/main/innilib/include/liby1.h"
#elif defined(__has_include) && __has_include("../../../../../!nugget/main/innilib/include/liby1.h")
#include "../../../../../!nugget/main/innilib/include/liby1.h"
#else
#include <liby1.h>
#endif

#endif /* ROCKBOX_Y2_LIBY1_H */
