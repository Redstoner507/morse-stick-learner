#pragma once

#include "app_mode.h"

void menuBegin();
// Renvoie true lorsqu'un mode a ete choisi.
bool menuUpdate(AppMode& selectedMode);
