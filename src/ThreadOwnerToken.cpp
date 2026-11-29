//
// Created by Plutex on 2026-11-29.
//

#include "PluSTL/Pointers/ThreadOwnerToken.h"

namespace Plu
{
    namespace
    {
        thread_local ThreadOwnerToken* gCurrentThreadOwnerToken = nullptr;
    }

    // The single definition behind PLUSTL_EXTERNAL_OWNER_TOKEN, for every library that links
    // PluBase. See ThreadOwnerToken.h for why it has to be one.
    ThreadOwnerToken*& CurrentThreadOwnerTokenSlot()
    {
        return gCurrentThreadOwnerToken;
    }
}
