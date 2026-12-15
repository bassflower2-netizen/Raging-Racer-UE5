#pragma once
#include "VehicleLoadouts.h"
#include "InputCoreTypes.h"

namespace RagingRacer
{
    // Race action mapping, independent of menu navigation.
    inline EActionSlot ResolveActionKey(const FKey& Key)
    {
        if (Key == EKeys::Gamepad_FaceButton_Left || Key == EKeys::One) return EActionSlot::Forward;
        if (Key == EKeys::Gamepad_FaceButton_Right || Key == EKeys::Two) return EActionSlot::Rear;
        if (Key == EKeys::Gamepad_FaceButton_Top || Key == EKeys::Three) return EActionSlot::Special;
        if (Key == EKeys::Gamepad_FaceButton_Bottom || Key == EKeys::Four) return EActionSlot::Defense;
        return EActionSlot::Count;
    }
}
