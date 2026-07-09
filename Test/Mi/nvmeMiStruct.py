
from ctypes import *

#############################################
# Example
# class Flags_bits(LittleEndianStructure):
#     _fields_ = [
#             ("logout", c_uint8, 1),
#             ("userswitch", c_uint8, 1),
#             ("suspend", c_uint8, 1),
#             ("idle", c_uint8, 1),
#         ]
#
# class Flags(Union):
#     _fields_ = [("b", Flags_bits),
#                 ("asbyte", c_uint8 *2)]
#
#     def __init__(self):
#         self.asbyte[0] = 0xc
#
# flags = Flags()
#
# print(flags.b.idle)
# print(flags.b.suspend)
# print(flags.b.userswitch)
# print(flags.b.logout)
#
# print(flags.asbyte[0])
# print(flags.asbyte[1])
############################################


################################################
# nvme_admin_cmd opcode
################################################
# MI response code
NVME_ADMIN = dict(delete_sq       = 0x00,
                  create_sq       = 0x01,
                  get_log_page    = 0x02,
                  delete_cq       = 0x04,
                  create_cq       = 0x05,
                  identify        = 0x06,
                  abort_cmd       = 0x08,
                  set_features    = 0x09,
                  get_features    = 0x0a,
                  async_event     = 0x0c,
                  activate_fw     = 0x10,
                  download_fw     = 0x11,
                  ns_attach       = 0x15,
                  keep_alive      = 0x18,
                  directive_send  = 0x19,
                  directive_recv  = 0x1A,
                  nvme_mi_send    = 0x1D,
                  nvme_mi_receive = 0x1E,
                  dbbuf           = 0x7C,
                  format_nvm      = 0x80,
                  security_send   = 0x81,
                  security_recv   = 0x82,
                  vendor_specific = 0xC0,
                  vsc_nondata     = 0xFC,
                  vsc_write       = 0xFD,
                  vsc_read        = 0xFE,
                  )

################################################
# nvme_admin_cmd
################################################
class nvme_admin_cmd(LittleEndianStructure):
    _pack_   = 1
    _fields_ = [
        ("opcode",          c_uint8),
        ("flags",           c_uint8),
        ("rsvd1",           c_uint16),
        ("nsid",            c_uint32),
        ("cdw2",            c_uint32),
        ("cdw3",            c_uint32),
        ("metadata",        c_uint64),
        ("addr",            c_uint64),
        ("metadata_len",    c_uint32),
        ("data_len",        c_uint32),
        ("cdw10",           c_uint32),
        ("cdw11",           c_uint32),
        ("cdw12",           c_uint32),
        ("cdw13",           c_uint32),
        ("cdw14",           c_uint32),
        ("cdw15",           c_uint32),
        ("timeout_ms",      c_uint32),
        ("result",          c_uint32),
    ]

################################################
# nvme_user_io
################################################
class nvme_user_io(LittleEndianStructure):
    _pack_   = 1
    _fields_ = [
        ("opcode",          c_uint8),
        ("flags",           c_uint8),
        ("control",         c_uint16),
        ("nblocks",         c_uint16),
        ("rsvd",            c_uint16),
        ("metadata",        c_uint64),
        ("addr",            c_uint64),
        ("slba",            c_uint64),
        ("dsmgmt",          c_uint32),
        ("reftag",          c_uint32),
        ("apptag",          c_uint16),
        ("appmask",         c_uint16),
    ]

################################################
# nvme_passthru_cmd
################################################
class nvme_passthru_cmd(LittleEndianStructure):
    _pack_   = 1
    _fields_ = [
        ("opcode",          c_uint8),
        ("flags",           c_uint8),
        ("rsvd1",           c_uint16),
        ("nsid",            c_uint32),
        ("cdw2",            c_uint32),
        ("cdw3",            c_uint32),
        ("metadata",        c_uint64),
        # ("addr",            c_uint64),
        ("addr",            POINTER(c_uint64)),
        ("metadata_len",    c_uint32),
        ("data_len",        c_uint32),
        ("cdw10",           c_uint32),
        ("cdw11",           c_uint32),
        ("cdw12",           c_uint32),
        ("cdw13",           c_uint32),
        ("cdw14",           c_uint32),
        ("cdw15",           c_uint32),
        ("timeout_ms",      c_uint32),
        ("result",          c_uint32),
    ]

################################################
# nvme identify controller command response
################################################

class nvme_id_power_state_b(LittleEndianStructure):
    _pack_   = 1
    _fields_ = [
        ("max_power",           c_uint16),  # centiwatts
        ("rsvd2",               c_uint8),
        ("flags",               c_uint8),
        ("entry_lat",           c_uint32),  # microseconds
        ("exit_lat",            c_uint32),  # microseconds
        ("read_tput",           c_uint8),
        ("read_lat",            c_uint8),
        ("write_tput",          c_uint8),
        ("write_lat",           c_uint8),
        ("idle_power",          c_uint16),
        ("idle_scale",          c_uint8),
        ("rsvd19",              c_uint8),
        ("active_power",        c_uint16),
        ("active_work_scale",   c_uint8),
        ("rsvd23",              c_uint8 *9),
    ]

class nvme_identify_ctrl_b(LittleEndianStructure):
    _pack_   = 1
    _fields_ = [
        ("vid",             c_uint16),
        ("ssvid",           c_uint16),
        ("sn",              c_uint8 *20),
        ("mn",              c_uint8 *40),
        ("fr",              c_uint8 *8),
        ("rab",             c_uint8),
        ("ieee",            c_uint8 *3),
        ("cmic",            c_uint8),
        ("mdts",            c_uint8),
        ("cntlid",          c_uint16),
        ("ver",             c_uint32),
        ("rtd3r",           c_uint32),
        ("rtd3e",           c_uint32),
        ("oaes",            c_uint32),
        ("rsvd96",          c_uint8 *160),
        ("oacs",            c_uint16),
        ("acl",             c_uint8),
        ("aerl",            c_uint8),
        ("frmw",            c_uint8),
        ("lpa",             c_uint8),
        ("elpe",            c_uint8),
        ("npss",            c_uint8),
        ("avscc",           c_uint8),
        ("apsta",           c_uint8),
        ("wctemp",          c_uint16),
        ("cctemp",          c_uint16),
        ("mtfa",            c_uint16),
        ("hmpre",           c_uint32),
        ("hmmin",           c_uint32),
        ("tnvmcap",         c_uint8 *16),
        ("unvmcap",         c_uint8 *16),
        ("rpmbs",           c_uint32),
        ("rsvd316",         c_uint8 *196),
        ("sqes",            c_uint8),
        ("cqes",            c_uint8),
        ("rsvd514",         c_uint8 *2),
        ("nn",              c_uint32),
        ("oncs",            c_uint16),
        ("fuses",           c_uint16),
        ("fna",             c_uint8),
        ("vwc",             c_uint8),
        ("awun",            c_uint16),
        ("awupf",           c_uint16),
        ("nvscc",           c_uint8),
        ("rsvd531",         c_uint8),
        ("acwu",            c_uint16),
        ("rsvd534",         c_uint8 *2),
        ("sgls",            c_uint32),
        ("rsvd540",         c_uint8 *1508),
        ("psd",             nvme_id_power_state_b *32),
        ("vs",              c_uint8 *1024),
    ]

class nvme_identify_ctrl(Union):
    _pack_   = 1
    _fields_ = [
        ("all",         c_uint8 *4096),
        ("d",           nvme_identify_ctrl_b),
    ]

class nvme_lbaf(LittleEndianStructure):
    _pack_   = 1
    _fields_ = [
        ("ms",           c_uint16),
        ("ds",           c_uint8),
        ("rp",           c_uint8),
    ]

class nvme_identify_ns_b(LittleEndianStructure):
    _pack_   = 1
    _fields_ = [
        ("nsze",            c_uint64),
        ("ncap",            c_uint64),
        ("nuse",            c_uint64),
        ("nsfeat",          c_uint8),
        ("nlbaf",           c_uint8),
        ("flbas",           c_uint8),
        ("mc",              c_uint8),
        ("dpc",             c_uint8),
        ("dps",             c_uint8),
        ("nmic",            c_uint8),
        ("rescap",          c_uint8),
        ("fpi",             c_uint8),
        ("rsvd33",          c_uint8),
        ("nawun",           c_uint16),
        ("nawupf",          c_uint16),
        ("nacwu",           c_uint16),
        ("nabsn",           c_uint16),
        ("nabo",            c_uint16),
        ("nabspf",          c_uint16),
        ("rsvd46",          c_uint16),
        ("nvmcap",          c_uint8 *16),
        ("rsvd64",          c_uint8 *40),
        ("nguid",           c_uint8 *16),
        ("eui64",           c_uint8 *8),
        ("lbaf",            nvme_lbaf *16),
        ("rsvd192",         c_uint8 *192),
        ("vs",              c_uint8 *3712),
    ]

class nvme_identify_ns(Union):
    _pack_   = 1
    _fields_ = [
        ("all",         c_uint8 *4096),
        ("d",           nvme_identify_ns_b),
    ]

################################################
#   NVMe-MI Receive Command Request Message
################################################

################################################
#   Read NVMe-MI Data Structure Response data
################################################
class RNMDS_nvm_subsystem_info_s(LittleEndianStructure):
    _pack_   = 1
    _fields_ = [
        ("nump",            c_uint8),
        ("mjr",             c_uint8),
        ("mnr",             c_uint8),
        ("reserved",        c_uint8 *29),
    ]

class pInfo_pcieSpc_b(LittleEndianStructure):
    _pack_   = 1
    _fields_ = [
        ("PCIeMaxPaloadSize",                   c_uint8),
        ("PCIeSupportLinkSpeedVector",          c_uint8),
        ("PCIeCurrentLinkSpeed",                c_uint8),
        ("PCIeMaxLinkWidth",                    c_uint8),
        ("PCIeNegotiatedLinkWidth",             c_uint8),
        ("PCIePortNumber",                      c_uint8),
        ("reserved",                            c_uint8 *18),
    ]

class pInfo_smbSpc_b(LittleEndianStructure):
    _pack_   = 1
    _fields_ = [
        ("CurrentVpdSmbusI2cAddr",              c_uint8),
        ("MaxVpdAccessSmbusI2cFrq",             c_uint8),
        ("CurrentMepSmbusI2cAddr",              c_uint8),
        ("MaxMepSmbusI2cFreq",                  c_uint8),
        ("NvmeBasicManagement",                 c_uint8),
        ("reserved",                            c_uint8 *19),
    ]

class portInfo_s(Union):
    _pack_   = 1
    _fields_ = [
        ("all",             c_uint8 *24),
        ("pcieSpc",         pInfo_pcieSpc_b),
        ("smbSpc",          pInfo_smbSpc_b),
    ]

class RNMDS_port_info_s(LittleEndianStructure):
    _pack_   = 1
    _fields_ = [
        ("porttype",        c_uint8),
        ("reserved",        c_uint8),
        ("MaxMCTPxfUnit",   c_uint16),
        ("reserved1",       c_uint8 *4),
        ("ptypeSpc",        portInfo_s),
    ]

class RNMDS_contorller_list_s(LittleEndianStructure):
    _pack_   = 1
    _fields_ = [
        ("NOD",             c_uint16),          # Number of Identifier
        ("ID",              c_uint16 *15),      # Identifier
    ]

class RNMDS_controller_info_s(LittleEndianStructure):
    _pack_   = 1
    _fields_ = [
        ("PORTID",          c_uint8),       # Port Identifer
        ("reserved",        c_uint8 *4),
        ("PRII",            c_uint8),       # PCIe Routing ID Information
        ("PRI",             c_uint16),      # PCIe Routing ID
        ("PciVid",          c_uint16),      # PCIe Vendor ID
        ("PciDid",          c_uint16),      # PCIe Device ID
        ("PciSubVid",       c_uint16),      # PCIe Subsystem Vendor ID
        ("PciSubDid",       c_uint16),      # PCIe Subsystem Device ID
        ("reserved",        c_uint8 *16),
    ]

class OSCDS_CommandType_b(LittleEndianStructure):
    _pack_   = 1
    _fields_ = [
        ("reserved0",       c_uint8, 3),
        ("NMIMT",           c_uint8, 4),       # NVMe-MI Message Type
        ("reserved1",       c_uint8, 1),
    ]

class OptionallySupportCommandDataStructure_b(LittleEndianStructure):
    _pack_   = 1
    _fields_ = [
        ("CT",              OSCDS_CommandType_b),       # Number of Commands
        ("Opcode",          c_uint8),
    ]

class RNMDS_optional_command_support_s(LittleEndianStructure):
    _pack_   = 1
    _fields_ = [
        ("NUMCMD",          c_uint16),       # Number of Commands
        ("CMD",             OptionallySupportCommandDataStructure_b *15),
    ]

class RNMDS_management_ep_buffer_command_support_list_s(LittleEndianStructure):
    _pack_   = 1
    _fields_ = [
        ("NUMCMD",          c_uint16),       # Number of Commands
        ("CMD",             OptionallySupportCommandDataStructure_b *15),
    ]

class nvmeMi_ReadNVMeMiDataStructure_Data_t(Union):
    _pack_   = 1
    _fields_ = [
        ("all",             c_uint8 * 64),
        ("nvmSubsysInfo",   RNMDS_nvm_subsystem_info_s),
        ("portInfo",        RNMDS_port_info_s),
        ("ctrllist",        RNMDS_contorller_list_s),
        ("ctrlinfo",        RNMDS_controller_info_s),
        ("optCmdSup",       RNMDS_optional_command_support_s),
        ("mepBufspl",       RNMDS_management_ep_buffer_command_support_list_s),
    ]

class NSHDS_nvm_subsystem_status_s(LittleEndianStructure):
    _pack_   = 1
    _fields_ = [
        ("reserved0",       c_uint8, 2),
        ("P1LA",            c_uint8, 1),        # Port 1 PCIe Link Active
        ("P0LA",            c_uint8, 1),        # Port 0 PCIe Link Active
        ("RNR",             c_uint8, 1),        # Reset Not Require
        ("DF",              c_uint8, 1),        # Drive Functional
        ("reserved1",       c_uint8, 2),
    ]


class NSHDS_composite_controller_status_s(LittleEndianStructure):
    _pack_   = 1
    _fields_ = [
        ("RDY",                 c_uint16,  1),      # Ready
        ("CFS",                 c_uint16,  1),      # Controller Fatal Status
        ("SHST",                c_uint16,  1),      # Shutdown Status
        ("reserved0",           c_uint16,  1),
        ("NSSRO",               c_uint16,  1),      # NVM Subsystem Reset Occured
        ("CECO",                c_uint16,  1),      # Controller Enable Change Occured
        ("NAC",                 c_uint16,  1),      # Namespace Attribute Changed
        ("FA",                  c_uint16,  1),      # Firmware Activated
        ("CSTS",                c_uint16,  1),      # Controller Status Change
        ("CTEMP",               c_uint16,  1),      # Controller Temperature
        ("PDLU",                c_uint16,  1),      # Percentage Used
        ("SPARE",               c_uint16,  1),      # Available Spare
        ("CWARN",               c_uint16,  1),      # Critical Warning
        ("reserved",            c_uint16,  3),
    ]

# NVM Subsystem Health Data Structure (NSHDS) - Response Data structure
class NvmSubsystemHealthDataStructure_Data_t(LittleEndianStructure):
    _pack_   = 1
    _fields_ = [
        ("NSS",             NSHDS_nvm_subsystem_status_s),              # NVM Subsystem Status
        ("SW",              c_uint8),                                   # smart warning
        ("CTEMP",           c_uint8),                                   # Composite Temperature
        ("PDLU",            c_uint8),                                   # Percentage Drive Life Used
        ("CCS",             NSHDS_composite_controller_status_s),       # Composite Controller Status
        ("reserved",        c_uint8 *2),
    ]

class NvmSubsystemHealthDataStructure_Data_s(Union):
    _pack_   = 1
    _fields_ = [
        ("all",             c_uint8 *8),              # NVM Subsystem Status
        ("d",               NvmSubsystemHealthDataStructure_Data_t),
    ]

class CHDS_CtrlStatus(LittleEndianStructure):
    _pack_   = 1
    _fields_ = [
        ("RDY",                 c_uint16,  1),      # Ready
        ("CFS",                 c_uint16,  1),      # Controller Fatal Status
        ("SHST",                c_uint16,  2),      # Shutdown Status
        ("NSSRO",               c_uint16,  1),      # NVM Subsystem Reset Occured
        ("CECO",                c_uint16,  1),      # Controller Enable Change Occured
        ("NAC",                 c_uint16,  1),      # Namespace Attribute Changed
        ("FA",                  c_uint16,  1),      # Firmware Activated
        ("reserved",            c_uint16,  8),
    ]

class CHDS_CriticalWarn(LittleEndianStructure):
    _pack_   = 1
    _fields_ = [
        ("ST",                  c_uint8,  1),      # Spare Threshold
        ("TAUT",                c_uint8,  1),      # Temperature Above or Under Threshold
        ("RD",                  c_uint8,  1),      # Reliability Degraded
        ("RO",                  c_uint8,  1),      # Read Only
        ("VMBF",                c_uint8,  1),      # Volatile Memory Backup Failed
        ("reserved",            c_uint8,  3),
    ]

# NVM Subsystem Health Data Structure (NSHDS) - Response Data structure
class ControllerHealthDataStructure_Data_t(LittleEndianStructure):
    _pack_   = 1
    _fields_ = [
        ("CTLID",           c_uint16),                                  # controller identifier
        ("CSTS",            CHDS_CtrlStatus),                           # Controller Status
        ("CTEMP",           c_uint16),                                   # Composite Temperature
        ("PDLU",            c_uint8),                                   # Percentage Drive Life Used
        ("SPARE",           c_uint8),                                   # Available Spare
        ("CWARN",           CHDS_CriticalWarn),                         # Critival Warning
        ("reserved",        c_uint8 *7),
    ]

class ControllerHealthDataStructure_Data_s(Union):
    _pack_   = 1
    _fields_ = [
        ("all",             c_uint8 *16),
        ("d",               ControllerHealthDataStructure_Data_t),
    ]

class VitalProductData_Header_t(LittleEndianStructure):
    _pack_   = 1
    _fields_ = [
        ("IPMIVER",         c_uint8),                                  # IPMI Format Version Number
        ("IUAOFF",          c_uint8),                                  # Internal Use Area Starting Offset
        ("CIAOFF",          c_uint8),                                   # Chassis Info Area Starting Offset
        ("BIAOFF",          c_uint8),                                   # Board Info Area Starting Offset
        ("PIAOFF",          c_uint8),                                   # Product Info Area Starting Offset
        ("MRIOFF",          c_uint8),                                   # MultiRecord Info Area Starting Offset
        ("reserved",        c_uint8),
        ("CHCHK",           c_uint8),                                   # Common Header Checksum
    ]

class VitalProductData_Header_s(Union):
    _pack_   = 1
    _fields_ = [
        ("all",             c_uint8 *8),
        ("d",               VitalProductData_Header_t),
    ]

################################################
#   MCTP
################################################
class Mctp_header_b(LittleEndianStructure):
    _pack_   = 1
    _fields_ = [
        # DW0
        ("Byte1rw",     c_uint8, 1),
        ("DSA",         c_uint8, 7),    # Destination Slave Address
        ("CmdCode",     c_uint8),       # Command Code = MCTP = 0x0Fh
        ("ByteCnt",     c_uint8),       # Byte Count
        ("Byte3rw",     c_uint8, 1),
        ("SSA",         c_uint8, 7),    # Source Slave Address
        # DW1
        ("HdrVer",      c_uint8, 4),    # Hdr Version
        ("MctpRsv",     c_uint8, 4),
        ("DestEID",     c_uint8),       # Destination Endpoint ID
        ("SrcEID",      c_uint8),       # Source Endpoint ID
        ("MsgTag",      c_uint8, 3),    # Message tag
        ("TO",          c_uint8, 1),    # Tag Owner
        ("PktSeq",      c_uint8, 2),    # Packet sequence number
        ("EOM",         c_uint8, 1),    # End of message
        ("SOM",         c_uint8, 1),    # Start of message
    ]

class MCTP_HEADER_t(Union):
    _pack_   = 1
    _fields_ = [
        ("dw",          c_uint32 *2),
        ("d",           Mctp_header_b),
    ]

class Mi_header_b(LittleEndianStructure):
    _pack_   = 1
    _fields_ = [
        ("MT",          c_uint8, 7),    # Message type
        ("IC",          c_uint8, 1),    # Integrity Check
        ("CSI",         c_uint8, 1),    # command slot ID
        ("R",           c_uint8, 2),    # Reserved
        ("NMIMT",       c_uint8, 4),    # NVMe-MI Message Type
        ("ROR",         c_uint8, 1),    # Request or Response
        ("MEB",         c_uint8, 1),    # Management Endpoint Buffer
        ("Reserved",    c_uint8, 7),
    ]

class MI_HEADER_t(Union):
    _pack_   = 1
    _fields_ = [
        ("dw",          c_uint32),
        ("d",           Mi_header_b),
    ]

class ReqNVMeMiDataStruct_b(LittleEndianStructure):
    _pack_   = 1
    _fields_ = [
        ("CTRLID",      c_uint16),      # Controller ID
        ("PORTID",      c_uint8),       # Port ID
        ("DTYP",        c_uint8),       # Data Structure type
    ]

class ConfigGet_b(LittleEndianStructure):
    _pack_   = 1
    _fields_ = [
        ("configurationId",     c_uint32,  8),   # configuration identifier
        ("CIS0",                c_uint32, 24),  # configuration specific
        ("CIS1",                c_uint32),      # configuration specific
    ]

class ConfigGet_SMBusFreq_b(LittleEndianStructure):
    _pack_   = 1
    _fields_ = [
        ("configurationId",     c_uint8),
        ("reserved0",           c_uint16),
        ("portId",              c_uint8),
        ("reserved1",           c_uint32),
    ]

class ConfigGet_TransmissionUnitSize_b(LittleEndianStructure):
    _pack_   = 1
    _fields_ = [
        ("configurationId",     c_uint8),
        ("reserved0",           c_uint16),
        ("portId",              c_uint8),
        ("reserved1",           c_uint32),
    ]

class ReqConfigurationGet_t(Union):
    _pack_   = 1
    _fields_ = [
        ("d",                       ConfigGet_b),
        ("SMBusFrequency",          ConfigGet_SMBusFreq_b),
        ("TransmissionUnitSize",    ConfigGet_TransmissionUnitSize_b),
    ]


class ConfigSet_b(LittleEndianStructure):
    _pack_   = 1
    _fields_ = [
        ("configurationId",     c_uint32,  8),   # configuration identifier
        ("CIS0",                c_uint32, 24),  # configuration specific
        ("CIS1",                c_uint32),      # configuration specific
    ]

class ConfigSet_SMBusFreq_b(LittleEndianStructure):
    _pack_   = 1
    _fields_ = [
        ("configurationId",     c_uint8),
        ("frequency",           c_uint16,  4),
        ("reserved0",           c_uint16, 12),
        ("portId",              c_uint8),
        ("reserved1",           c_uint32),
    ]

class HealthStautsChange_b(LittleEndianStructure):
    _pack_   = 1
    _fields_ = [
        ("RDY",                 c_uint32,  1),      # Ready
        ("CFS",                 c_uint32,  1),      # Controller Fatal Status
        ("SHST",                c_uint32,  1),      # Shutdown Status
        ("NSSRO",               c_uint32,  1),      # NVM Subsystem Reset Occured
        ("CECO",                c_uint32,  1),      # Controller Enable Change Occured
        ("NAC",                 c_uint32,  1),      # Namespace Attribute Changed
        ("FA",                  c_uint32,  1),      # Firmware Activated
        ("CSCHNG",              c_uint32,  1),      # Controller Status Change
        ("CTEMP",               c_uint32,  1),      # Controller Temperature
        ("PDLU",                c_uint32,  1),      # Percentage Used
        ("SPARE",               c_uint32,  1),      # Available Spare
        ("CWARN",               c_uint32,  1),      # Critical Warning
        ("reserved",            c_uint32, 20),
    ]

class ConfigSet_HealthStatusChange_b(LittleEndianStructure):
    _pack_   = 1
    _fields_ = [
        ("configurationId",     c_uint32,  8),
        ("reserved0",           c_uint32, 24),
        ("MIHSC_s",             HealthStautsChange_b),
    ]

class ConfigSet_TransmissionUnitSize_b(LittleEndianStructure):
    _pack_   = 1
    _fields_ = [
        ("configurationId",     c_uint8),
        ("reserved0",           c_uint16),
        ("portId",              c_uint8),
        ("size",                c_uint16),
        ("reserved1",           c_uint16),
    ]

class ReqConfigurationSet_t(Union):
    _pack_   = 1
    _fields_ = [
        ("d",                       ConfigSet_b),
        ("SMBusFrequency",          ConfigSet_SMBusFreq_b),
        ("HealthStatusChange",      ConfigSet_HealthStatusChange_b),
        ("TransmissionUnitSize",    ConfigSet_TransmissionUnitSize_b),
    ]

class ReqNVMeSubsystemHealthStatusPoll_b(LittleEndianStructure):
    _pack_   = 1
    _fields_ = [
        ("reserved0",   c_uint32),
        ("reserved1",   c_uint32, 31),
        ("CS",          c_uint32,  1),
    ]

class ReqControllerHealthStatusPoll_b(LittleEndianStructure):
    _pack_   = 1
    _fields_ = [
        # DW0
        ("SCTLID",      c_uint32, 16),  # Starting Controller ID
        ("MAXRENT",     c_uint32,  8),  # Maximum Response Entries
        ("INCF",        c_uint32,  1),  # Include PCI Functions
        ("INCPF",       c_uint32,  1),  # Include SR-IOV Physical Functions
        ("INCVF",       c_uint32,  1),  # Include SR-IOV Virtual Functions
        ("reserved0",   c_uint32,  4),
        ("ALL",         c_uint32,  1),  # report all
        # DW1
        ("CSTS",        c_uint32,  1),  # Controller Stauts Changes
        ("CTEMP",       c_uint32,  1),  # Composite Temperature Changes
        ("PDLU",        c_uint32,  1),  # Percentage Used
        ("SPARE",       c_uint32,  1),  # Available Spare
        ("CWARN",       c_uint32,  1),  # Critical Warning
        ("reserved1",   c_uint32, 26),
        ("CCF",         c_uint32,  1),  # Clear Changed Flags
    ]

class ReqVpdRead_b(LittleEndianStructure):
    _pack_   = 1
    _fields_ = [
        ("DOFST",       c_uint16),      # Data Offset
        ("reserved0",   c_uint16),
        ("DLEN",        c_uint16),      # Data Length
        ("reserved1",   c_uint16),
    ]

class ReqVpdWrite_b(LittleEndianStructure):
    _pack_   = 1
    _fields_ = [
        ("DOFST",       c_uint16),      # Data Offset
        ("reserved0",   c_uint16),
        ("DLEN",        c_uint16),      # Data Length
        ("reserved1",   c_uint16),
    ]

class ReqReset_b(LittleEndianStructure):
    _pack_   = 1
    _fields_ = [
        ("reserved0",   c_uint16),      # Data Offset
        ("reserved1",   c_uint8),
        ("resetType",   c_uint8),       # Data Length
        ("reserved2",   c_uint16),
    ]

class NVMeManagementReqDW_t(Union):
    _pack_   = 1
    _fields_ = [
        ("dw",          c_uint32 *2),
        ("mids",        ReqNVMeMiDataStruct_b),                 # 00h - Read NVMe-MI Structure
        ("NVMSubHSP",   ReqNVMeSubsystemHealthStatusPoll_b),    # 01h - NVM Subsystem Health Status Poll
        ("CHSP",        ReqControllerHealthStatusPoll_b),       # 02h - Controller Health Status Poll
        ("cfgSet",      ReqConfigurationSet_t),                 # 03h - Confoguration Set
        ("cfgGet",      ReqConfigurationGet_t),                 # 04h - Confoguration Get
        ("vpdRead",     ReqVpdRead_b),                          # 05h - VPD Read
        ("vpdWrite",    ReqVpdWrite_b),                         # 06h - VPD Write
        ("reset",       ReqReset_b),                            # 07h - Reset
    ]

class Command_ReqMsg_b(LittleEndianStructure):
    _pack_   = 1
    _fields_ = [
        # DW0
        ("NMH",         MI_HEADER_t),   # NVMe-MI Message Header
        # DW1
        ("OPC",         c_uint8),       # Opcode
        ("reserved",    c_uint8 *3),
        # DW2
        ("reqDW",       NVMeManagementReqDW_t),
    ]

class Command_ReqMsg_s(Union):
    _pack_   = 1
    _fields_ = [
        ("dw",          c_uint32 *4),
        ("d",           Command_ReqMsg_b),
    ]

########################################################
# Response message
########################################################

class RespNVMeMiDataStruct_b(LittleEndianStructure):
    _pack_   = 1
    _fields_ = [
        ("datalen",     c_uint16),
        ("reserved",    c_uint8),
    ]

class RespControllerHealthStatusPoll_b(LittleEndianStructure):
    _pack_   = 1
    _fields_ = [
        ("reserved",    c_uint16),
        ("RENT",        c_uint8),
    ]

class RespConfigGet_SMBusFreq_b(LittleEndianStructure):
    _pack_   = 1
    _fields_ = [
        ("value",       c_uint8, 4),
        ("reserved1",   c_uint8, 4),
        ("reserved2",   c_uint8 *2),
    ]

class RespConfigGet_TransmissionUnitSize_b(LittleEndianStructure):
    _pack_   = 1
    _fields_ = [
        ("size",        c_uint16),
        ("reserved",    c_uint8),
    ]

class RespConfigurationGet_t(Union):
    _pack_   = 1
    _fields_ = [
        ("SMBusFrequency",          RespConfigGet_SMBusFreq_b),
        ("TransmissionUnitSize",    RespConfigGet_TransmissionUnitSize_b),
    ]

class NVMeManagementResponse_t(Union):
    _pack_   = 1
    _fields_ = [
        ("all",         c_uint8 *3),
        ("mids",        RespNVMeMiDataStruct_b),                # 00h - Read NVMe-MI Structure
        # ("NVMSubHSP",   RespNVMeSubsystemHealthStatusPoll_b),   # 01h - NVM Subsystem Health Status Poll
        ("CHSP",        RespControllerHealthStatusPoll_b),      # 02h - Controller Health Status Poll
        # ("cfgSet",      RespConfigurationSet_t),                # 03h - Confoguration Set
        ("cfgGet",      RespConfigurationGet_t),                # 04h - Confoguration Get
        # ("vpdRead",     RespVpdRead_b),                         # 05h - VPD Read
        # ("vpdWrite",    RespVpdWrite_b),                        # 06h - VPD Write
        # ("reset",       RespReset_b),                           # 07h - Reset
    ]

class Command_RespMsg_b(LittleEndianStructure):
    _pack_   = 1
    _fields_ = [
        # DW0
        ("NMH",         MI_HEADER_t),   # NVMe-MI Message Header
        # DW1
        ("status",      c_uint8),       # Status
        ("NMRESP",      NVMeManagementResponse_t),  # NVMe Management Response
    ]

class Command_RespMsg_s(Union):
    _pack_   = 1
    _fields_ = [
        ("dw",          c_uint32 *4),
        ("d",           Command_RespMsg_b),
    ]

class InvalidParameterErrorRespField_b(LittleEndianStructure):
    _pack_   = 1
    _fields_ = [
        ("ErrBit",      c_uint8, 3),       # Bit in Request Message of the parameter [0:7]
        ("Reserved",    c_uint8, 5),       #
        ("ErrByte",     c_uint16),         # Byte in Request Message of the parameter [0:65535]
    ]

class InvalidParameterErr_t(LittleEndianStructure):
    _pack_   = 1
    _fields_ = [
        ("status",      c_uint8),
        ("PEL",         InvalidParameterErrorRespField_b),
    ]

class InvalidParaErr_s(Union):
    _pack_   = 1
    _fields_ = [
        ("all",         c_uint32),
        ("d",           InvalidParameterErr_t),
    ]


################################################
# MCTP over SMBus/I2C packet
################################################
class Mctp_ctrl_resp_header_b(LittleEndianStructure):
    _pack_   = 1
    _fields_ = [
        ("MT",          c_uint8, 7),    # Message type
        ("IC",          c_uint8, 1),    # Integrity Check
        ("RQ",          c_uint8, 1),    # Request bit
        ("D",           c_uint8, 1),    # Datagram bit
        ("rsvd",        c_uint8, 1),    #
        ("InstanceID",  c_uint8, 5),    # Instance ID
        ("CommandCode", c_uint8),       # Command Code
        ("CompletionCode", c_uint8),
    ]

class MCTP_CTRL_HEADER_t(Union):
    _pack_   = 1
    _fields_ = [
        ("dw",          c_uint32),
        ("d",           Mctp_ctrl_resp_header_b),
    ]

class MctpControlResponse_t(Union):
    _pack_   = 1
    _fields_ = [
        ("dw",          c_uint32),
        ("d",           Mctp_ctrl_resp_header_b),
    ]

class MctpCommand_RespMsg_b(LittleEndianStructure):
    _pack_   = 1
    _fields_ = [
        # DW0
        ("MctpCtrlHrd", MCTP_CTRL_HEADER_t),   # NVMe-MI Message Header
        # DW1
        ("status",      c_uint8),       # Status
        ("NMRESP",      MctpControlResponse_t),  # NVMe Management Response
    ]

class MCTP_Command_RespMsg_s(LittleEndianStructure):
    _pack_   = 1
    _fields_ = [
        ("MctpHrd",     MCTP_HEADER_t),
        ("d",           MctpCommand_RespMsg_b),
    ]

################################################
# global disk information
################################################

class DiskIOInfo_t(LittleEndianStructure):
    _pack_   = 1
    _fields_ = [
        ("status",          c_uint32),
        ("nr_thread",       c_uint32),
        ("nr_loop",         c_uint32),
        ("nr_trunk",        c_uint32),
        ("sz_trunk",        c_uint64),
        ("nr_block",        c_uint64),
        ("sz_block",        c_uint64),
        ("max_sector",      c_uint32),
        ("slot",            c_uint32),
        ("nsid",            c_uint32),
        ("stream_support",  c_uint32),
        ("id_ctrl",         nvme_identify_ctrl),
        ("id_ns",           nvme_identify_ns),
    ]

#######################################################
# Response Code
#######################################################
ResponseMessageStatusValue = {
    "Success" :                                             0x00,
    "More Processing Require":                              0x01,
    "Internal Error":                                       0x02,
    "Invalid Command Opcode":                               0x03,
    "Invalid Parameter":                                    0x04,
    "Invalid Command Size":                                 0x05,
    "Invalid Command Input Data Size":                      0x06,
    "Access Denied":                                        0x07,
    "VPD Update Exceeded":                                  0x20,
    "PCIe Inaccessible":                                    0x21,
    "Management Endpoint Buffer Cleared Due to Sanitize":   0x22,
    "Enclosure Services Failure":                           0x23,
    "Enclosure Service Transfer Failure":                   0x24,
    "Enclosure Failure":                                    0x25,
    "Enclosure Services Transfer Refused":                  0x26,
    "Unsupported Enclosure Function":                       0x27,
    "Enclosure Services Unavailable":                       0x28,
    "Enclosure Degraded":                                   0x29,
    "Sanitize in Progress":                                 0x2A,
}


#######################################################
# Optional Admin Command Support(OACS)
#######################################################
OptionalAdminCommandSupportBit = {
    "Security S/R" :                                        0b000000000001,
    "FormatNVM" :                                           0b000000000010,
    "Firmware C/D" :                                        0b000000000100,
    "NamespaceManagementCap" :                              0b000000001000,
    "Device Self-Test" :                                    0b000000010000,
    "Directives" :                                          0b000000100000,
    "NVMe-MI S/R" :                                         0b000001000000,
    "VirtualizationManagementCmd" :                         0b000010000000,
    "DoorbellBufferConfigCmd" :                             0b000100000000,
    "GetLBA Status capability" :                            0b001000000000,
    "reserved" :                                            0b010000000000,
}

#######################################################
#
#######################################################
