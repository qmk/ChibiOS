/*
    ChibiOS - Copyright (C) 2006-2026 Giovanni Di Sirio.

    Licensed under the Apache License, Version 2.0 (the "License");
    you may not use this file except in compliance with the License.
    You may obtain a copy of the License at

        http://www.apache.org/licenses/LICENSE-2.0

    Unless required by applicable law or agreed to in writing, software
    distributed under the License is distributed on an "AS IS" BASIS,
    WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
    See the License for the specific language governing permissions and
    limitations under the License.
*/

#ifndef HAL_H
#define HAL_H

/* Only the stream interfaces and message type are needed on the host.*/
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

typedef int msg_t;
#define MSG_OK      0
#define MSG_TIMEOUT (-1)
#define MSG_RESET   (-2)

#include "hal_objects.h"
#include "hal_streams.h"

#endif /* HAL_H */
