#include "MemorySection.h"
MODULE_SECTION_DRAM

#include "Debug.h"
#include "MemAlloc.h"
#include "State.h"
// ------------Undef------------
#define DUMP_FUNCTION (0)
// -----------------------------
#if DBG_STATE_CTX
#if (FULL_STATE_DUMP == ENABLE)
dlink_t MODULE_SECTION_DTCM running_ctx;
uint32_t MODULE_SECTION_DTCM running_ctx_cnt = U32_MAX;
static void DRAM_CODE State_DumpRunTime(state_ctx_t *ctx);
#endif
#endif // DBG_STATE_CTX

void state_ctx_dump(state_ctx_t *ctx)
{
#if (DUMP_FUNCTION == FEATURE_SUPPORTED)

    const state_machine_t *stm = (const state_machine_t *)ctx->stm;
    uint8_t *sig = (uint8_t *) &stm->sig;
    Debug_Log(cLogCommon, cLogInfo, ("---stm %c%c%c%c dump start---\n", sig[0], sig[1], sig[2], sig[3]));
#if DBG_STATE_CTX
    #if (FULL_STATE_DUMP == ENABLE)
    Debug_Log(cLogCommon, cLogInfo, ("ctx %X s %u create_elapsed_ms:%d start_elapsed_ms:%d\n",
                                    ctx,
                                    ctx->step,
                                    time_elapsed_in_ms(ctx->create_time),
                                    time_elapsed_in_ms(ctx->start_time)));
    State_DumpRunTime(ctx);
    #endif //#if (FULL_STATE_DUMP == ENABLE)
#else
    Debug_Log(cLogCommon, cLogInfo, ("ctx %X s %u\n", (uintptr_t)ctx, ctx->step));

#endif

    if (stm->dump)
    {
        Debug_Log(cLogCommon, cLogInfo, ("stm usr dump\n"));
        stm->dump(ctx);
    }
    Debug_Log(cLogCommon, cLogInfo, ("---stm %c%c%c%c dump end---\n", sig[3], sig[2], sig[1], sig[0]));

#endif
}

#if DBG_STATE_CTX
/*
 * dump a single state ctx.
 */
void
state_ctx_dump(state_ctx_t *ctx);

/*
 * dump all the state ctx in running_ctx list when support DBG_STATE_CTX.
 */
void
state_ctx_dump_all(void);

void state_ctx_register(state_ctx_t *ctx)
{
#if (FULL_STATE_DUMP == ENABLE)
    if (running_ctx_cnt == U32_MAX) {
        running_ctx_cnt = 0;
        dlink_init(&running_ctx);
    }

    ctx->create_time = PLATFORM_RTC_READ();
    dlink_entry_init(&ctx->dlink);
    dlink_push_tail(&running_ctx, &ctx->dlink);
    running_ctx_cnt++;
#endif //#if (FULL_STATE_DUMP == ENABLE)
}

void state_ctx_dump_all(void)
{
#if (DUMP_FUNCTION == FEATURE_SUPPORTED)

#if (FULL_STATE_DUMP == ENABLE)
    dlink_entry_t   *entry;

    if ((U32_MAX == running_ctx_cnt) || (0 == running_ctx_cnt))
    {
        Debug_Log(cLogCommon, cLogInfo, ("---STM dump empty---\n"));
        return;
    }

    Debug_Log(cLogCommon, cLogInfo, ("---STM dump all start---\n"));
    dlink_foreach(&running_ctx, entry)
    {
        state_ctx_t             *ctx = STR_PTR_FROM_MEMBER(entry, state_ctx_t, dlink);
        state_ctx_dump(ctx);
    }
    Debug_Log(cLogCommon, cLogInfo, ("---STM dump all end---\n"));
#endif //#if (FULL_STATE_DUMP == ENABLE)

#endif
}

static const uint32_t cTimeOutTicksOf5s = 0x989680; //one tick is 0.5 us, 5s = 1000*1000*5*2 ticks, scale is 256
static const uint32_t cTimeOutTicksOf5sTriggerMask = 0x5555AAAA;
static const uint8_t cFlagInited = 0x55;
#define TICK2MSEC_(T)            ((uint32_t)((T) / TIMER_TICK_PER_USEC) / 1000)

typedef enum _WarningLogType_t
{
    cStateNotInited,
    cStateStepNbOverflow,
    cStateStepChanged,
    cStateStepExecCntBigger,
    cStateStepExecTimeLonger
}WarningLogType_t;

/**
 *
 * State_LogWarning
 * @brief  print the warning log of state machine.
 *
 * @param[in] ctx: the pointer for general state machine framework
 * @param[in] warningLogType: the log type of warning.
 * @return: none
 *
 * @see
 */
static void State_LogWarning(state_ctx_t * ctx, WarningLogType_t warningLogType)
{
    const state_machine_t * stm = (const state_machine_t *)ctx->stm;
    uint8_t *        sig = (uint8_t *) &stm->sig;

    switch (warningLogType)
    {
        case cStateNotInited:
            Debug_Log(cLogCommon, cLogWarning, ("ctx[0x%x], smr[%c%c%c%c] is not initialized!\n", (uintptr_t) ctx, sig[3], sig[2], sig[1], sig[0]));
            break;

        case cStateStepNbOverflow:
            Debug_Log(cLogCommon, cLogWarning, ("ctx[0x%x], smr[%c%c%c%c] exceeds MAX_STATE_STEP_NUMBER !\n", (uintptr_t) ctx, sig[3], sig[2], sig[1], sig[0]));
            break;

        case cStateStepChanged:
            Debug_Log(cLogCommon, cLogWarning, ("ctx[0x%x], smr[%c%c%c%c], is changed to step[%d]  \n", (uintptr_t) ctx, sig[3], sig[2], sig[1], sig[0], ctx->step));
            break;

        case cStateStepExecCntBigger:
            Debug_Log(cLogCommon, cLogWarning, ("ctx[0x%x], smr[%c%c%c%c], step[%d] has run %u times\n", (uintptr_t) ctx, sig[3], sig[2], sig[1], sig[0], ctx->step, ctx->execCntArray[ctx->step]));
            break;

        case cStateStepExecTimeLonger:
            Debug_Log(cLogCommon, cLogWarning, ("ctx[0x%x], smr[%c%c%c%c], step[%d] has run >= 5s\n", (uintptr_t) ctx, sig[3], sig[2], sig[1], sig[0], ctx->step));
            break;

        default:
            break;
    }
}

/**
 *
 * State_UpdateRunTimeStart
 * @brief  start to update the run time of state machine.
 *
 * @param[in] ctx: the pointer for general state machine framework
 * @param[in] pExecTime: the execution time  of state machine step
 * @return: none
 *
 * @see
 */
static __forceinline void
State_UpdateRunTimeStart(state_ctx_t* ctx, uint32_t *pExecTime)
{
    *pExecTime = PLATFORM_RTC_READ();
    if(ctx->initFlag != cFlagInited)
    {
        State_LogWarning(ctx, cStateNotInited);
        MEM_SET(ctx->execTimeArray, 0, sizeof(ctx->execTimeArray));
        MEM_SET(ctx->execCntArray, 0, sizeof(ctx->execCntArray));
        ctx->initFlag = cFlagInited;
    }
}

/**
 *
 * State_UpdateRunTimeEnd
 * @brief  end to update the run time of state machine.
 *
 * @param[in] ctx: the pointer for general state machine framework
 * @param[in] curStep: the current step of state machine
 * @param[in] pExecTime: the execution time  of state machine step
 * @return: none
 *
 * @see
 */
static __forceinline void
State_UpdateRunTimeEnd(state_ctx_t* ctx, uint8_t curStep, uint32_t * pExecTime)
{
    //already triggered 5s timeout ticks? then some thine wrong already, and dont need to do the run time update
    if(ctx->execTimeArray[curStep] == cTimeOutTicksOf5sTriggerMask)
    {
         return;
    }
    else
    {
        *pExecTime = *pExecTime - PLATFORM_RTC_READ();
        ctx->execTimeArray[curStep] += *pExecTime;
        ctx->execCntArray[curStep]++;
    }

    if (ctx->execCntArray[curStep] >1000 && (ctx->execCntArray[curStep]%1000) == 5)//reduce the print frequency
    {
        State_LogWarning(ctx, cStateStepExecCntBigger);
    }

    if (ctx->execTimeArray[curStep] >= cTimeOutTicksOf5s)
    {
        State_LogWarning(ctx, cStateStepExecTimeLonger);
        ctx->execTimeArray[curStep] = cTimeOutTicksOf5sTriggerMask;
    }
}

/**
 *
 * State_DumpRunTime
 * @brief  dump the run time of every step for state machine.
 *
 * @param[in] ctx: the pointer for general state machine framework
 * @return none
 *
 * @see
 */
static void
State_DumpRunTime(state_ctx_t *ctx)
{
#if (FULL_STATE_DUMP == ENABLE)
    int                     ret;
    const state_machine_t*  stm = NULL;
    uint8_t                nbSteps;

    stm = (const state_machine_t *) ctx->stm;
    nbSteps = stm->nr_steps;

    for (uint8_t i = 0; i < nbSteps; i++)
    {
        Debug_Log(cLogCommon, cLogInfo, ("ctx %X step %d runtime: %d ms\n",
                                    ctx,
                                    i,
                                    TICK2MSEC_(ctx->execTimeArray[i])));
    }
#endif //#if (FULL_STATE_DUMP == ENABLE)
}

#endif // DBG_STATE_CTX

state_ctx_t *State_CreateStateMachine(uint32_t sz)
{
    state_ctx_t *ctx = NULL;//MEM_AllocBuffer(sz, 4);

    if (ctx == NULL) {
        Debug_Log(cLogCommon, cLogError, ("no memory to create state\n"));
        return NULL;
    }

#if (FULL_STATE_DUMP == ENABLE)
    state_ctx_register(ctx);
#endif

    return ctx;
}

/*
 * destroy a state ctx.
 */
void State_DestoryStateMachine(state_ctx_t *ctx)
{
#if DBG_STATE_CTX

#if (FULL_STATE_DUMP == ENABLE)
    extern uint32_t  running_ctx_cnt;
    if (time_elapsed_in_ms(ctx->start_time) >= DBG_STATE_CTX_TIME_CORDON)
    {
        Debug_Log(cLogCommon, cLogInfo, ("ctx %X run time exceed 30s\n",ctx));
        state_ctx_dump(ctx);
    }

    dlink_remove_entry(&ctx->dlink);
    running_ctx_cnt--;
#endif //#if (FULL_STATE_DUMP == ENABLE)

#endif

    //MEM_FreeBuffer(ctx);
}

int State_RunStateMachine(state_ctx_t *ctx)
{
    int                     ret;
    const state_machine_t   *stm;
    const st_func_t         *fn;
    uint8_t                      *state;

    stm = (const state_machine_t *) ctx->stm;
    fn = stm->funcs;
    state = &ctx->step;

#if (FULL_STATE_DUMP == ENABLE)
    if (ctx->step == 0)
    {
        ctx->start_time = PLATFORM_RTC_READ();
    }
#endif

    do
    {
        if (*state >= stm->nr_steps) {
            Debug_Log(cLogCommon, cLogError, ("State error: state:%x, step:%d, nr_steps:%d\n", (uintptr_t)ctx, *state, stm->nr_steps));
            ASSERT(0);
        }

#if DBG_STATE_CTX
        uint8_t   curStep = *state;  //*state may be changed after the execution of ret = fn[*state](ctx);
        uint32_t  execTime; //the State_RunStateMachine will be nested in the execution of ret = fn[*state](ctx);
        //in the last step, the State_DestoryStateMachine will be called, the ctx memory will be release, can not collect the run time
        bool isSkipLastStep = ((curStep + 1) == stm->nr_steps);
        if(!isSkipLastStep)
        {
            State_UpdateRunTimeStart(ctx, &execTime);
        }
#endif

        ret = fn[*state](ctx);

#if DBG_STATE_CTX
        if(!isSkipLastStep)
        {
            State_UpdateRunTimeEnd(ctx, curStep, &execTime);
        }
#endif

        if (ret == stm_cont) {
            *state += 1;
        }
        else if (ret == stm_jmp) {

        }
        else if (ret == stm_pause) {

        }
        else if (ret == stm_quit) {
        }
    } while (ret == stm_cont || ret == stm_jmp);
    return ret;
}

state_ctx_t *State_PopFirstInList(LinkHeadTail_t* pList)
{
    SlinkEntry_t *entry = SlPopFromHead(pList);

    if (entry != NULL) {
        return STR_PTR_FROM_MEMBER(entry, state_ctx_t, link);
    }

    return NULL;
}

void State_RunStateList(LinkHeadTail_t* pList)
{
    state_ctx_t     *ctx;
    LinkHeadTail_t  localList;

    SlMove(&localList, pList);

    while ((ctx = State_PopFirstInList(&localList)) != NULL) {
        State_RunStateMachine(ctx);
    }
}

int State_RunNextState(void *ctx)
{
    state_next_step((state_ctx_t *) ctx);
    return State_RunStateMachine((state_ctx_t *) ctx);
}

void State_DumpStateList(char *s, LinkHeadTail_t* pList)
{
    SlinkEntry_t *entry;

    Debug_Log(cLogCommon, cLogInfo, ("%s\n", s));

    SL_FOR_EACH(entry, pList)
    {
        state_ctx_t *ctx = STR_PTR_FROM_MEMBER(entry, state_ctx_t, link);
        state_ctx_dump(ctx);
    }
}

inline void
State_PendToStateList(LinkHeadTail_t* pList, state_ctx_t *ctx)
{
    SlAddToTail(pList, &ctx->link);
}

inline void
State_InsertToStateList(LinkHeadTail_t* pList,       state_ctx_t *ctx)
{
    SlAddToHead(pList, &ctx->link);
}

/*
 * init a state ctx.
 */
void State_InitState(
    state_ctx_t           *state_ctx,
    const state_machine_t    *stm,
    cmpl_func_t              cmpl,
    void                     *priv)
{
    state_ctx->cmpl = cmpl;
    state_ctx->priv = priv;
    state_ctx->step = 0;
    state_ctx->stm = stm;
    state_ctx->flags = 0;
    state_ctx->err = cEcNoError;

#if DBG_STATE_CTX
    if(stm->nr_steps>MAX_STATE_STEP_NUMBER)
    {
        State_LogWarning(state_ctx, cStateStepNbOverflow);
        dbg_assert(0);
    }
    MEM_SET(state_ctx->execTimeArray, 0, sizeof(state_ctx->execTimeArray));
    MEM_SET(state_ctx->execCntArray, 0, sizeof(state_ctx->execCntArray));
    state_ctx->initFlag = cFlagInited;
#endif
}

uint8_t State_GetLastStep(state_ctx_t *ctx)
{
    const state_machine_t   *stm = (const state_machine_t *) ctx->stm;
    return stm->nr_steps - 1;
}
