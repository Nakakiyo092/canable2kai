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

// USB device initialization (tinyUSB)

#ifndef CANABLE2KAI_USB_DEVICE_H
#define CANABLE2KAI_USB_DEVICE_H

#include <stddef.h>
#include <stdint.h>

#define USB_SERIAL_LEN      24U     // Characters of the USB serial number (unique device ID in hex)

void MX_USB_Device_Init(void);
size_t usb_get_serial(uint16_t *str, size_t max_chars);

#endif // CANABLE2KAI_USB_DEVICE_H
