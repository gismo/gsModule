/** @file gsModuleTemplateInit.cpp

    @brief Legacy init file for gsModuleTemplate.

    This file is part of the G+Smo library.

    This Source Code Form is subject to the terms of the Mozilla Public
    License, v. 2.0. If a copy of the MPL was not distributed with this
    file, You can obtain one at http://mozilla.org/MPL/2.0/.

    Author(s): H.M. Verhelst

    Used in the legacy build path (GISMO_BUILD_MODULE_LIB=OFF): this
    translation unit compiles the module's non-template code into
    libgismo. Note that including headers does not by itself instantiate
    templates - template classes still need explicit instantiation units
    (the *_.cpp pattern, see gsClass_.cpp).
*/

#include <gsModuleTemplate/gsClass.h>
#include <gsModuleTemplate/gsHeader2.h>
