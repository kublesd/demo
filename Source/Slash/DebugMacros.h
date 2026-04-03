#pragma once
#include "DrawDebugHelpers.h"

#define Draw_DebugSphere(location) if(GetWorld()) DrawDebugSphere(GetWorld(), location, 8.f, 12, FColor::Red, false, 5.f);

#define Draw_DebugSphere_SingleFrame(location, color) \
if(GetWorld()) DrawDebugSphere(GetWorld(), location, 30.f, 12, color, false, -1.f, 0, 1.f);

#define Draw_DebugLine(Start,End) if(GetWorld()) DrawDebugLine(GetWorld(), Start, End, FColor::Red, true, -1.f, 0, 1.f);

#define Draw_DebugLine_SingleFrame(Start,End) if(GetWorld()) DrawDebugLine(GetWorld(), Start, End, FColor::Red, false, -1.f, 0, 1.f);

#define Draw_DebugPoint(location) if(GetWorld()) DrawDebugPoint(GetWorld(), location, 30.f, FColor::Red, true);

#define Draw_DebugPoint_SingleFrame(location) if(GetWorld()) DrawDebugPoint(GetWorld(), location, 30.f, FColor::Red);

#define Draw_DebugVector(Start,End) if(GetWorld()) \
{\
Draw_DebugLine(Start,End);\
Draw_DebugPoint(End);\
}

#define Draw_DebugVector_SingleFrame(Start,End) if(GetWorld()) \
{\
Draw_DebugLine_SingleFrame(Start,End);\
Draw_DebugPoint_SingleFrame(End);\
}

#define Draw_DebugCapsule(location,quat) if(GetWorld()) DrawDebugCapsule(GetWorld(), location, 30.f, 15.f, quat, FColor::Black, true, -1.f, 0, 1.f);
