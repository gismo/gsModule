/** @file gsModuleTemplateInit.cpp

    @brief Legacy init file for gsModuleTemplate.

    This file is part of the G+Smo library.

    This Source Code Form is subject to the terms of the Mozilla Public
    License, v. 2.0. If a copy of the MPL was not distributed with this
    file, You can obtain one at http://mozilla.org/MPL/2.0/.

    Author(s): H.M. Verhelst

    Used in the legacy build path (GISMO_BUILD_MODULE_LIB=OFF).
    Including the module headers here forces their compilation into libgismo
    when building as an OBJECT library.
*/

#include <gsModuleTemplate/gsClass.h>
#include <gsModuleTemplate/gsHeader2.h>
