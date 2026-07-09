#pragma once

#ifdef __cplusplus
extern "C" {
#endif

#include "LinkList.h"
#include "ErrorCodes.h"

#define DBG_STATE_CTX               0
#define FULL_STATE_DUMP DISABLE //To save memory, we could choose to disabel the full state dump

#define DBG_STATE_CTX_TIME_CORDON   30000   // ms

/*
 * the state machine return steps
 */
#define stm_cont            1
#define stm_jmp             2
#define stm_pause           3
#define stm_quit            4
#define MAX_STATE_STEP_NUMBER 13

typedef int (*cmpl_func_t) (void *);

/*
 * the header file is for general state machine framework
 */
typedef struct _state_ctx_t
{
    SlinkEntry_t    link;   // link used to the state pending.
    uint8_t         step;   // current step of state machine
    uint8_t         flags;  // ST_F_XXX
    const void      *stm;   // associated state machine;
    void            *priv;  // upper module used;
    cmpl_func_t     cmpl;   // call back function.
    Error_t         err;    // the err ;
#if DBG_STATE_CTX
    #if (FULL_STATE_DUMP == ENABLE)
    dlink_entry_t   dlink;  // link entry to chain all state contexts together
    uint32_t        create_time;
    uint32_t        start_time;
    #endif
    uint32_t        execTimeArray[MAX_STATE_STEP_NUMBER]; // record the executing time of every function
    uint16_t        execCntArray[MAX_STATE_STEP_NUMBER]; // record the executing count of every function
    uint8_t         initFlag;
#endif
} state_ctx_t;

typedef int (*st_func_t) (state_ctx_t * st_ctx);

// change step of state_ctx_t
#define state_step_set(s, u) \
    do                       \
    {                        \
        (s)->step = u;       \
    } while (0);

// move step to next step
#define state_next_step(s)                \
    do                                    \
    {                                     \
        ((state_ctx_t *) (s))->step += 1; \
    } while (0);

/*
 * the state machine data structure
 *
 */
typedef struct _state_machine_t
{
    uint32_t         sig;                // state machine signature, debugging purpose
    const st_func_t *funcs;             // state-specific handler
    uint8_t          nr_steps;           // # states
    void (*dump) (state_ctx_t * ctx);   // dump routine, debugging purpose
}state_machine_t;

/*
 * state ctx creation example:
 * To create a read state ctx:
 *
 * read_ctx_t *rd_ctx = (read_ctx_t *) State_CreateStateMachine(sizeof(read_ctx_t));
 *  ... ...
 *
 */
state_ctx_t *
State_CreateStateMachine(uint32_t sz);

/*
 * dump all the state ctx in the list.
 */
void
State_DumpStateList(char *s, LinkHeadTail_t* pList);

/*
 * run a state ctx.
 */
int
State_RunStateMachine(state_ctx_t *ctx);

/*
 * restart state ctx from pending list.
 */
void
State_RunStateList(LinkHeadTail_t* pList);

/*
 * jump to next step and run it.
 */
int
State_RunNextState(void *ctx);

/*
 * get pending state ctx node from pending list
 */
state_ctx_t *
State_PopFirstInList(LinkHeadTail_t* pList);

/*
 * pend a state ctx node to waiting list
 */
void State_PendToStateList(LinkHeadTail_t* pList, state_ctx_t *ctx);

/*
 * insert a state ctx node to the head of waiting list
 */
void State_InsertToStateList(LinkHeadTail_t* pList,       state_ctx_t *ctx);

/*
 * init a state ctx.
 */
void State_InitState(
    state_ctx_t           *state_ctx,
    const state_machine_t    *stm,
    cmpl_func_t              cmpl,
    void                     *priv);

/*
 * destroy a state ctx.
 */
void State_DestoryStateMachine(state_ctx_t *ctx);

uint8_t State_GetLastStep(state_ctx_t *ctx);

#ifdef __cplusplus
}
#endif

