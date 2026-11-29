#pragma once

#include<Adafruit_GFX.h>
#include "Routes.hpp"

class NavGraph {
    public:
        Route currentRoute = Route::Home;
        void navigateTo(Adafruit_GFX& gfx, Route route);
};