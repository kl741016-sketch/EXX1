#include <stdint.h>

#define MSG_ENTRY_SIZE              (16)
#define DSPEC_PUID_MASK             (0xFF00) //Temp use 0xFF for B5 (128, 256) PUs
#define DSPEC_PUID_SHIFT            (0x8)

typedef struct
{
    uint32_t     opCode     :8;
    uint32_t     vfId       :7;
    uint32_t     totalNlb   :17;

    uint32_t     laa;

    uint32_t     direction  :1;
    uint32_t     rand4k     :1;
    uint32_t     xferflag   :1;
    uint32_t     nb         :8;               ///< number of block (unit size depends on address type)
    uint32_t     hostCmdId  :9;
    uint32_t     dataFormat :6;                /// LBAF
    uint32_t     nsId       :5;                ///< name space identifier (zero based) to support 16NS or stream
    uint32_t     fua        :1;                ///< Force Unit Access
    uint32_t     initialLbaRefTag;             ///< Expected Initial Lba Reference Tag

    union
    {
        uint32_t dw[2];
        struct
        {
            uint32_t    dspec       :16;
            uint32_t    sLaaofst    :8;
            uint32_t    eLaaofst    :8;
            uint32_t    dType       :4;
            uint32_t    lbaNb       :16;//lbacnt
            uint32_t    pstream   :5;
            uint32_t    stream    :5;
            uint32_t    close       :1;
            uint32_t    reserved    :1;
        } ioWt;
        struct
        {
            uint32_t    sLaaofst    : 8;
            uint32_t    eLaaofst    : 8;
            uint32_t    lbaNb       :16;//lbacnt
            uint32_t    sqId        : 8;
            uint32_t    rsv         :24;
        } ioRd;
        struct
        {
            uint32_t    trimBufAddr;
            uint32_t    wunc        : 1;
            uint32_t    entryCnt    :15; //max: 256.
            uint32_t    reqCnt      :16; //max: 256 entry * 2 taa count = 512
        }ioTrim;
        struct
        {
            uint32_t    puId        : 8;
            uint32_t    stream      : 8;
            uint32_t    entryCnt    :16;
            uint32_t    bufAddr;
        } ioReWrite;
        struct
        {
            uint32_t    streamBMP     ;
            uint32_t    rsvd          ;
        } ioFlush;
   };
} IpcIoCmdEntry_t;

typedef union MultiChunkRequest_t
{
    uint32_t all32;
    struct
    {
        uint32_t        multiChunk   : 1;   ///< Enable multiChunk feature
        uint32_t        chunkMode    : 2;   ///< 0:First / 1:Middle / 2:Last Chunk
        uint32_t        leftNlb      :17;   ///< left block count for large command transfer
        uint32_t        chunkId      : 9;   ///< Chunk Index
        uint32_t        metaPerAu    : 3;   ///< 0:0 1:8 2:64
    };
} MultiChunkRequest_t;

typedef union _MsgRW_t
{
    uint32_t all[MSG_ENTRY_SIZE];
    struct
    {
        //IPCC Info(total 32B)
        IpcIoCmdEntry_t     xferEntry;
        uint32_t            error;
        MultiChunkRequest_t chunkInfo;

        //Local Msg Info(total 32B)
        void*              next;            ///< pointer of next msg

        uint32_t           css      : 6;
        uint32_t           ssdCnt   : 9;
        uint32_t           flowCtrl : 1;
        uint32_t           reserved :16;

        uint32_t           ssdIndex;                                 ///< SSD Index
        uint32_t           bufIdx;
        //uint32_t           metaPtrH;           ///< Metadata Pointer H
        //uint32_t           metaPtrL;           ///< Metadata Pointer L
        union
        {
            struct
            {
                uint32_t           msgIdx       :16;
                uint32_t           die          :16;
                // Fixed Msg monitor service info can't modify
                union
                {
                    uint32_t       all32;
                    struct
                    {
                        uint32_t   divCnt       : 6;
                        uint32_t   srvCnt       : 6;
                        uint32_t   xferDone     : 2;
                        uint32_t   mediaDone    : 2;
                        uint32_t   chkDone      : 1;
                        uint32_t   mcodDone     : 1;
                        uint32_t   frccounter   : 9;
                        uint32_t   raidrecovery : 5;
                    };
                };
                uint32_t           fragIdS;
                uint32_t           fragIdE;
            }rd;
            struct
            {
                uint32_t            srvdLaaCnt  :16; // write cmd serviced LAA cnt
                uint32_t            wdrCnt      : 4; // write divided reqCnt
                uint32_t            puSN        :12;
                uint16_t            bufIdx[3];
                uint8_t             updateDone  : 1;
                uint32_t            abortCMD    : 1;
                uint8_t             wXferWait   : 1;
                uint8_t             step        : 5;
                uint8_t             flushBmp;
            }wr;
            struct
            {
                uint32_t            flushissue   ;
                uint32_t            flushdone    ;
                uint32_t            reserve_DW[2];
            }fh;
            struct  //Only for reWrite command
            {
                uint32_t            puSN;
                uint32_t            startLaa;
                uint32_t            endLaa;
                uint32_t            nextEntry   : 8;
                uint32_t            step        : 4;
                uint32_t            currLaaCnt  : 6;
                uint32_t            taaBufIdx   : 8;
                uint32_t            newEntry    : 1;
                uint32_t            halt        : 1;
                uint32_t            taaDone     : 1;
                uint32_t            cmplt       : 1;
                uint32_t            rsvd        : 2;
            }rw;
        };
    };
} MsgRW_t;