/*
    BHVR's Core Audio Implementation.
*/
#pragma once

#include <cstdint>
#include <string>

namespace BHVR::Core::Audio {
    struct AudioItem {
        std::string AudioPath;
        uint32_t SampleRate;
        uint16_t SecondsDuration; // Cannot be higher than 18 hours, 12 minutes, 15 seconds.
        bool Looping;

        void PlaceIn();
    };
}