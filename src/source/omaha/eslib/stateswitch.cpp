/* ---------- headers */

#include "omaha\eslib\stateswitch.h"
#include "core\corelib\cseries\cseries_asserts.h"

#include <xtl.h>
#include <string.h>

/* ---------- constants */

#define __STATESWITCH_CPP_FILE__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\eslib\\stateSwitch.cpp"

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

namespace ens
{
    BStateSwitcher::BStateSwitcher(void)
    {
        memset(this, 0, sizeof(*this));
    }

    BStateSwitcher::BStateSwitcher(void (*pInitFunc)(void *), void *pInitFuncData, bool primary, int stackCommitSize, int stackReserveSize, void *pPrimaryFiber)
    {
        memset(this, 0, sizeof(*this));
        init(pInitFunc, pInitFuncData, primary, stackCommitSize, stackReserveSize, pPrimaryFiber);
    }

    BStateSwitcher::~BStateSwitcher(void)
    {
        deinit();
    }

    bool BStateSwitcher::init(void (*pInitFunc)(void *), void *pInitFuncData, bool primary, int stackCommitSize, int stackReserveSize, void *pPrimaryFiber)
    {
        deinit();

        assert_decomp(NULL != pInitFunc, __STATESWITCH_CPP_FILE__, 40);
        assert_decomp(stackCommitSize >= 4096, __STATESWITCH_CPP_FILE__, 41);
        assert_decomp(stackReserveSize >= 4096, __STATESWITCH_CPP_FILE__, 42);
        assert_decomp(stackCommitSize <= stackReserveSize, __STATESWITCH_CPP_FILE__, 43);

        if (pPrimaryFiber)
        {
            mpPrimaryFiber = pPrimaryFiber;
        }

        if (!mpPrimaryFiber)
        {
            mpPrimaryFiber = GetCurrentFiber();
            if (mpPrimaryFiber < reinterpret_cast<void *>(0x10000))
            {
                mpPrimaryFiber = ConvertThreadToFiber(NULL);
            }
            if (!mpPrimaryFiber)
            {
                return false;
            }
        }

        mpFiber = CreateFiber(stackCommitSize, pInitFunc, pInitFuncData);
        if (!mpFiber)
        {
            return false;
        }

        return true;
    }

    int BStateSwitcher::begin(void)
    {
        assert_decomp(mpFiber, __STATESWITCH_CPP_FILE__, 78);

        if (mpFiber)
        {
            SwitchToFiber(mpFiber);
        }

        return mReturnStatus;
    }

    void BStateSwitcher::ret(void)
    {
        assert_decomp(mpFiber, __STATESWITCH_CPP_FILE__, 86);
        assert_decomp(mpPrimaryFiber, __STATESWITCH_CPP_FILE__, 87);

        if (mpPrimaryFiber)
        {
            SwitchToFiber(mpPrimaryFiber);
        }
    }

    void BStateSwitcher::deinit(void)
    {
        if (mpFiber)
        {
            DeleteFiber(mpFiber);
            mpFiber = NULL;
        }

        if (mpPrimaryFiber)
        {
            mpPrimaryFiber = NULL;
        }
    }
}

/* ---------- private code */
