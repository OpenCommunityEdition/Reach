#pragma once
#ifndef __STATESWITCH_H__
#define __STATESWITCH_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

namespace ens
{
    class BStateSwitcher
    {
    public:
        BStateSwitcher(void);
        BStateSwitcher(void (*pInitFunc)(void *), void *pInitFuncData, bool primary, int stackCommitSize, int stackReserveSize, void *pPrimaryFiber);
        ~BStateSwitcher(void);

        bool init(void (*pInitFunc)(void *), void *pInitFuncData, bool primary, int stackCommitSize, int stackReserveSize, void *pPrimaryFiber);
        int begin(void);
        void ret(void);
        void deinit(void);

        void setReturnStatus(int status)
        {
            mReturnStatus = status;
        }

        void *getFiber(void) const
        {
            return mpFiber;
        }

    private:
        int mStatus;
        int mReturnStatus;
        void *mpFiber;
        void *mpPrimaryFiber;
    };
}

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __STATESWITCH_H__
