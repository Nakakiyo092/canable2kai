///////////////////////////////////////////////////////////////////////////////
// GNU General Public License v3.0
//
// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
// GNU General Public License for more details.
//
// Full license text: https://www.gnu.org/licenses/gpl-3.0.txt
// See also: LICENSE in the root of this repository
///////////////////////////////////////////////////////////////////////////////


// Access to the non-volatile memory, implemented for each board

#ifndef CANABLE2KAI_NVM_STORAGE_H
#define CANABLE2KAI_NVM_STORAGE_H

#include "board.h"

// Read num 64-bit words from the start of the data area. Erased words read as all 1.
void nvm_storage_read(uint64_t *data, uint32_t num);

// Replace the content of the data area with num 64-bit words
HAL_StatusTypeDef nvm_storage_write(const uint64_t *data, uint32_t num);

#endif // CANABLE2KAI_NVM_STORAGE_H
