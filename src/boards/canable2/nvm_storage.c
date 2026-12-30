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


// Non-volatile memory: the last page of the internal flash

#include "nvm_storage.h"

#define NVM_PAGE_NUMBER_DATA      63U               /* Page number of data area (see RM0440-5.3.1) */
#define NVM_ERASE_OK              0xFFFFFFFFU
#define NVM_ADDR_ORIGIN           0x0801F800U       /* Start address of data area in flash */

// Read the data area in the flash memory
void nvm_storage_read(uint64_t *data, uint32_t num)
{
    for (uint32_t i = 0; i < num; i++)
        data[i] = ((const uint64_t *)NVM_ADDR_ORIGIN)[i];
}

// Write the data to the data area in the flash memory
// Note: No wear leveling — every write erases and rewrites the entire page,
// consuming one flash erase cycle (~10,000–100,000 cycles rated). Acceptable
// because config writes are infrequent in normal operation.
HAL_StatusTypeDef nvm_storage_write(const uint64_t *data, uint32_t num)
{
    // Unlock the flash
    HAL_FLASH_Unlock();

    // Erase the page
    FLASH_EraseInitTypeDef erase;
    erase.TypeErase = FLASH_TYPEERASE_PAGES;
    erase.Banks = FLASH_BANK_1;
    erase.Page = NVM_PAGE_NUMBER_DATA;
    erase.NbPages = 1;

    uint32_t error = 0;
    if (HAL_FLASHEx_Erase(&erase, &error) != HAL_OK || error != NVM_ERASE_OK)
    {
        HAL_FLASH_Lock();
        return HAL_ERROR;
    }

    // Write the data
    for (uint32_t i = 0; i < num; i++)
    {
        if (HAL_FLASH_Program(FLASH_TYPEPROGRAM_DOUBLEWORD, NVM_ADDR_ORIGIN + i * sizeof(uint64_t), data[i]) != HAL_OK)
        {
            HAL_FLASH_Lock();
            return HAL_ERROR;
        }
    }

    // Lock the flash
    HAL_FLASH_Lock();
    return HAL_OK;
}
