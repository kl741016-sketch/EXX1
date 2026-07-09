#!/usr/bin/env python3
# ******************************************************************************
# Copyright (c) 2020 Marvell.  All rights reserved.
# The following file is subject to the limited use license agreement by and
# between Marvell and you, your employer or other entity on behalf of whom
# you act. In the absence of such license agreement the following file is
# subject to Marvell’s standard Limited Use License Agreement
# ******************************************************************************

from sys import stderr
import tkinter as tk
from tkinter import PhotoImage, ttk
from tkinter import filedialog
from tkinter import messagebox
import datetime
from numbers import Number
import os
import ctypes
from pathlib import Path
import sys
from tkinter import simpledialog
import subprocess
import tf_utils as tf
import time
import lzma

class PST_GUI(ttk.Frame):

    def __init__(self):
        self.window = tk.Tk()
        self.window.protocol("WM_DELETE_WINDOW", self.on_closing)
        #self.main_database = Workbook()
        users_home = os.path.expanduser("~")
        work_folder = "pst_working"
        self.working_folder = os.path.join(users_home, work_folder)
        if not os.path.exists(self.working_folder):
            os.makedirs(self.working_folder)
            self.do_popup_show_info("Working Folder created at: " + self.working_folder)
        self.main_database_path = ""
        self.version = "1.6"
        self.system = sys.platform
        self.window.title("Platform Security Tool Suite GUI - Version: " + self.version + "  OS: " + self.system +"   Marvell Semiconductor Inc. - Copyright 2021 - All Rights Reserved")
        self.keyword_list = tf.load_json_file("keyword.json")
        self.restrictions_by_project_list = self.convert_csv_file_to_list("TIM_Cfg_cd.csv")
        self.block_template_list = list()
        self.project_names_list = list()
        self.script_list = ["Select a script",
                            "------------------------------------------------------------------------------",
                            "Operations on keys: ",
                            "       Generate an RSA or AES key",
                            "       Generate an RSA or AES key with a key hash",
                            "       Generate an ECDSA key",
                            "       Generate an ECDSA key with a key hash",
                            "       Convert a key",
                            "       Interrogate a key",
                            "       Wrap (encrypt) a Raw Hex formatted AES key",
                            "       Wrap (encrypt) a Binary formatted AES key",
                            "       UnWrap (decrypt) a Raw Hex formatted AES key",
                            "       UnWrap (decrypt) a Binary formatted AES key",
                            "------------------------------------------------------------------------------",
                            "Trusted Image Module Operations: ",
                            "       Build a TIMV4 binary",
                            "       Attach an Externally Generated Digital Signature",
                            "------------------------------------------------------------------------------",
                            "Encryption: ",
                            "       Encrypt a file with AES-GCM",
                            "       Encrypt a file with AES-CTR",
                            "       Encrypt a file with AES-CBC",
                            "       Encrypt a file with AES-GCM and apply an Encrypted Image Header",
                            "       Encrypt a file with AES-CTR and apply an Encrypted Image Header",
                            "       Encrypt a file with AES-CBC and apply an Encrypted Image Header",
                            "       Encrypt a file with AES-GCM and apply the Legacy Encrypted Image Header",
                            "       Encrypt a file with AES-CTR and apply the Legacy Encrypted Image Header",
                            "       Encrypt a file with AES-CBC and apply the Legacy Encrypted Image Header",
                            "------------------------------------------------------------------------------",
                            "Measurement and Compound Device Identifier (CDI): ",
                            "       Measure a file and apply a Legacy Measured Image Header",
                            "       Measure a file and apply the Measured Image Header with Hash Algorithm",
                            "       Derive a key from a CDI value",
                            "------------------------------------------------------------------------------",
                            "Digital Signatures: ",
                            "       Digitally Sign a File",
                            "       Digitally Sign an eHSM AUTHCmd",
                            "------------------------------------------------------------------------------",
                            "Error Correction: ",
                            "       Apply an Error Correcting CodeWord (ECC) to up to 256 bits of data"
                            ]
        self.current_script_command = ""
        self.create_widgets()
        self.extract_block_name_and_description("", False)
        self.populate_tim_templates_selection()
        self.guidance_text.insert("1.0", tf.get_delimited_segment_from_helpfile("copyright_and_more"))

    def create_widgets(self):
        # tabbed pages
        self.tab_control = ttk.Notebook(self.window)
        self.tab1 = ttk.Frame(self.tab_control)
        self.tab2 = ttk.Frame(self.tab_control)
        self.tab3 = ttk.Frame(self.tab_control)
        #self.tab_control.bind('<<NotebookTabChanged>>', self.clear_tab_markers)
        self.tab_control.add(self.tab1, text = "TIM Text Descriptor Development")
        self.tab_control.add(self.tab2, text = "Workflows and Scripting")
        self.tab_control.add(self.tab3, text="Utilities and Documentation")
        self.tab_control.pack(expand=1, fill = 'both')
        # build widgets on tab1
        self.open_file_button = ttk.Button(self.tab1, text="Open File...", command=self.open_tim_file)
        self.open_file_button.grid(row=3, column=6, sticky="W")
        self.save_file_button = ttk.Button(self.tab1, text="Save File", command=self.save_tim_file)
        self.save_file_button.grid(row=3, column=7, sticky="W")
        self.saveas_file_button = ttk.Button(self.tab1, text="Save As...", command=self.save_as_tim_file)
        self.saveas_file_button.grid(row=3, column=8, sticky="W")
        self.label_main_text = tk.Label(self.tab1, text="Main Text")
        self.label_main_text.grid(row=2, column=0, sticky = "W")
        self.main_text = tk.Text(self.tab1, height=30, width=90, bg="#193549", fg="snow", insertbackground="white")
        self.main_text.config(font=("consolas", 11), undo=True, wrap='word')
        self.main_text.grid(row=3, column=0, rowspan=14, columnspan=4, sticky="W")
        self.main_text.bind('<ButtonRelease-1>', self.get_cursor_position)
        self.scrollb = ttk.Scrollbar(self.tab1, command=self.main_text.yview)
        self.scrollb.grid(row=3, column=4, sticky='nsew',rowspan=14)
        self.main_text['yscrollcommand'] = self.scrollb.set
        self.label_current_file = tk.Label(self.tab1, text="Current File Name")
        self.label_current_file.grid(row=17, column=0, sticky="W")
        self.current_file_text = tk.Entry(self.tab1, width=98, bg="lightgray")
        self.current_file_text.grid(row=17, column=1, sticky="W", columnspan=3)

        # The block templates
        self.block_template_label = tk.Label(self.tab1, text="Block Templates")
        self.block_template_label.grid(row=1, column=0, sticky="W")
        self.template_choice = ttk.Combobox(self.tab1, width=75)
        self.template_choice.grid(row=1, column=1, sticky="W", columnspan=2)
        self.add_block_template_button = ttk.Button(self.tab1, text="Add Block Template", command=self.add_block_template)
        self.add_block_template_button.grid(row=1, column=3, sticky="E")
        # the file templates
        self.file_template_label = tk.Label(self.tab1, text="Full TIM Templates")
        self.file_template_label.grid(row=0, column=0, sticky="W")
        self.file_template_choice = ttk.Combobox(self.tab1, width=75)
        self.file_template_choice.grid(row=0, column=1, sticky="W", columnspan=2)
        self.add_file_template_button = ttk.Button(self.tab1, text="Insert TIM Template", command=self.add_file_template_check)
        self.add_file_template_button.grid(row=0, column=3, sticky="E")

        #guidance text
        self.guidance_label = tk.Label(self.tab1, text="Help and Guidance")
        self.guidance_label.grid(row = 13, column=6, sticky="SW")
        self.guidance_text = tk.Text(self.tab1, height=22, width=50, bg="lightgrey")
        self.guidance_text.config(wrap='word')
        self.guidance_text.grid(row=14, column=6, sticky="SW", columnspan=4)
        self.guidance_text.bind('<ButtonRelease-1>', self.move_to_error)
        self.scrollb2 = ttk.Scrollbar(self.tab1, command=self.guidance_text.yview)
        self.scrollb2.grid(row=14, column=10, sticky='nsew')
        self.guidance_text['yscrollcommand'] = self.scrollb2.set

        # some action buttons
        self.build_file_button = ttk.Button(self.tab1, text="Build As...", command=self.build_as_tim_binary)
        self.set_color_label = tk.Label(self.tab1, text="Color Scheme")
        self.set_color_label.grid(row=17, column=6, sticky="E")
        self.set_color_combo = ttk.Combobox(self.tab1, width=20)
        self.set_color_combo.grid(row=17, column=7, sticky="E")
        color_schemes_list = ["Cobalt", "White on Gray", "Black on White", "White on Black", "White on Red", "White on Blue", "Black on Gray", "Gold on Green", "Navajo", "Royal", "Pink Madness", "Desert Sand"]
        self.set_color_combo['values'] = color_schemes_list
        self.set_color_combo.current(0)
        self.set_color_combo.bind('<<ComboboxSelected>>', self.set_main_text_scheme)
        self.main_busy_text = tk.Entry(self.tab1, width=10)
        self.main_busy_text.grid(row=17, column=8)
        self.main_busy_text.config(bg="green", fg="white")
        self.main_busy_text.insert(0, "Idle")
        self.build_file_button.grid(row=4, column=6, sticky="W")
        self.check_file_button = ttk.Button(self.tab1, text="Check for errors", command=self.precheck_for_errors)
        self.check_file_button.grid(row=4, column=7, sticky="W")
        self.compute_keyid_button = ttk.Button(self.tab1, text="Help compute a Key ID...", command=self.goto_keyid_compute_panel)
        self.compute_keyid_button.grid(row=5, column=6, sticky="W")
        self.compute_swprot_button = ttk.Button(self.tab1, text="Help compute a SW Protocol Version...", command=self.goto_swprot_compute_panel)
        self.compute_swprot_button.grid(row=5, column=7, sticky="W", columnspan=3)
        self.text_search_button = ttk.Button(self.tab1, text="<-- Search for Text (case insensitive)", command=self.search_text)
        self.text_search_button.grid(row=6, column=7, sticky = "W", columnspan=3)
        self.text_search_entry = tk.Entry(self.tab1, width=23)
        self.text_search_entry.grid(row=6, column=6, sticky="W")
        self.text_search_entry.config(bg="#193549", fg="snow", insertbackground="white")
        # restriction of blocks by project
        self.restriction_frame = tk.LabelFrame(self.tab1, text="Restrict Blocks to Project", width=350, height=200)
        self.restriction_frame.grid(row=0, column=6, sticky="NW", rowspan=2, columnspan=4)
        self.project_combo = ttk.Combobox(self.restriction_frame, width=40)
        self.project_combo.grid(row=0, column=0, sticky="W", columnspan=2)
        self.project_set_button = ttk.Button(self.restriction_frame, text="Set", command=self.restrict_blocks_to_project)
        self.project_set_button.grid(row=1, column=0, sticky="W")
        self.project_reset_button = ttk.Button(self.restriction_frame, text="Reset", command= self.reset_block_list_to_default)
        self.project_reset_button.grid(row=1, column=1, sticky="E")

        for i in range(0, len(self.restrictions_by_project_list)):
            self.project_names_list.append(self.restrictions_by_project_list[i][0])
        self.project_names_list.insert(0, "Select a project")
        self.project_combo['values'] = self.project_names_list
        self.project_combo.current(0)

        # scripts panel
        # workflows
        self.workflow_frame = tk.LabelFrame(self.tab2, text="Suggested Workflows", width=850, height=200)
        self.workflow_frame.grid(row=0, column=0, sticky="NW")
        self.workflow_combo = ttk.Combobox(self.workflow_frame, width=100)
        self.workflow_combo.grid(row=0, column=0, sticky="W")
        self.workflow_list = ["Select a workflow", "eHSM - Secure-Encrypted Root TIM (TIM0) and a Generic TIM (TIM1) that contains two Firmware images",
        "eHSM - Secure-Encrypted-Measured with a Root and Generic TIM with two Firmware Images",
        "Create a compound image"]
        self.workflow_combo['values'] = self.workflow_list
        self.workflow_combo.current(0)
        self.workflow_combo.bind('<<ComboboxSelected>>', self.show_workflow)
        self.workflow_text = tk.Text(self.workflow_frame, width=85, height=5)
        self.workflow_text.grid(row=2, column=0, sticky="W", columnspan=2)
        self.workflow_text.config(wrap='word')
        self.workflow_text.config(bg="#193549", fg="snow", insertbackground="white")
        self.scrollb3 = ttk.Scrollbar(self.workflow_frame, command=self.workflow_text.yview)
        self.scrollb3.grid(row=2, column=2, sticky='nsew')
        self.workflow_text['yscrollcommand'] = self.scrollb3.set

        # scripts
        self.script_frame = tk.LabelFrame(self.tab2, text="Scripting", width=950, height = 400)
        self.script_frame.grid(row=1, column=0, sticky="NW", columnspan = 3)
        self.script_select_combo = ttk.Combobox(self.script_frame, width=100)
        self.script_select_combo.grid(row=0, column=0, sticky = "NW", columnspan=6)
        self.script_select_combo.bind("<<ComboboxSelected>>", self.handle_script)
        self.script_select_combo.delete(0, tk.END)
        self.script_select_combo['values'] = self.script_list
        self.script_select_combo.current(0)
        self.check_script_versions_button = ttk.Button(self.script_frame, text="Check Script Versions...", command=self.check_module_versions)
        self.check_script_versions_button.grid(row=0, column=5)
        self.script_select_button_help = tk.Label(self.script_frame, text="Fill in the required parameters below, then press 'Execute Script. Optional parameters may be added one to a line in the parameters box below. ")
        self.script_select_button_help.grid(row= 1, column=0, sticky="NW", columnspan=5)
        self.script_label = tk.Label(self.script_frame, text="Parameters")
        self.script_label.grid(row=2, column=0, sticky = "NW")
        self.script_text = tk.Text(self.script_frame, width = 51, height=11)
        self.script_text.grid(row=3, column=0, sticky="NW", columnspan=3)
        self.script_text.config(bg="#193549", fg="snow", insertbackground="white")
        #self.script_text.config(font=("consolas", 11), undo=True, wrap='word')
        self.script_text.config(font=("consolas", 11), undo=True, wrap='none')
        self.script_text.bind('<ButtonRelease-1>', self.get_help_on_parameter)
        self.script_text_scrollb = ttk.Scrollbar(self.script_frame, command=self.script_text.yview)
        self.script_text_scrollb.grid(row=3, column=3, sticky='nsew')
        self.script_text_h_scrollb = ttk.Scrollbar(self.script_frame, command=self.script_text.xview, orient='horizontal')
        self.script_text_h_scrollb.grid(row=4, column=0, sticky='nsew', columnspan=3)
        self.script_text['yscrollcommand'] = self.script_text_scrollb.set
        self.script_text['xscrollcommand'] = self.script_text_h_scrollb.set
        self.script_help_label = tk.Label(self.script_frame, text="Guidance (You may have to manually scroll to find what you're looking for!)")
        self.script_help_label.grid(row=2, column=4, sticky = "NW")
        self.script_help_text = tk.Text(self.script_frame, width = 84, height=11)
        self.script_help_text.grid(row=3, column=4, sticky="NW", columnspan=3)
        self.script_help_text.config(bg="#193549", fg="snow", insertbackground="white")
        self.script_help_text.config(font=("consolas", 11), undo=True, wrap='word')
        self.script_help_text_scrollb = ttk.Scrollbar(self.script_frame, command=self.script_help_text.yview)
        self.script_help_text_scrollb.grid(row=3, column=7, sticky='nsew')
        self.script_help_text['yscrollcommand'] = self.script_help_text_scrollb.set
        self.script_add_path_button = ttk.Button(self.script_frame, text="Add input filename at cursor...", command=self.script_put_path)
        self.script_add_path_button.grid(row=6, column=0, sticky="NW")
        self.script_add_outpath_button = ttk.Button(self.script_frame, text="Add output filename at cursor...", command = self.script_put_out)
        self.script_add_outpath_button.grid(row=6, column=1, sticky="NW", columnspan=2)
        self.command_line_label = tk.Label(self.script_frame, text="Command Line: (Not an input. Enter parameters above)")
        self.command_line_label.grid(row=8, column=0, sticky="NW", columnspan=2)
        self.command_line_entry = tk.Entry(self.script_frame, width = 184, state = 'readonly')
        self.command_line_entry.grid(row= 9, column=0, sticky="NW", columnspan=7)
        self.script_results_label = tk.Label(self.script_frame, text="Results")
        self.script_results_label.grid(row=10, column=0, sticky = "NW")
        self.script_results_text = tk.Text(self.script_frame, width=138, height=6)
        self.script_results_text.grid(row=11, column=0, sticky="NW", columnspan=7)
        self.script_results_text.config(bg="#193549", fg="snow", insertbackground="white")
        self.script_results_text.config(font=("consolas", 11), undo=True, wrap='word')
        self.script_results_text_scrollb = ttk.Scrollbar(self.script_frame, command=self.script_results_text.yview)
        self.script_results_text_scrollb.grid(row=11, column=7, sticky='nsew')
        self.script_results_text['yscrollcommand'] = self.script_results_text_scrollb.set
        self.script_execute_button = ttk.Button(self.script_frame, text="Execute Script", command=self.execute_script)
        self.script_execute_button.grid(row=12, column=0, sticky="NW")
        self.script_busy_text = tk.Entry(self.script_frame, width=10)
        self.script_busy_text.grid(row=12, column=1, sticky="W")
        self.script_busy_text.config(bg="GREEN", fg="white")
        self.script_busy_text.delete(0, tk.END)
        self.script_busy_text.insert(0, "Idle")

        # utilities panel - key id
        self.keyid_frame = tk.LabelFrame(self.tab3, text="Compute Key ID", font='bold' )
        self.keyid_frame.grid(row=0, column=0, sticky = "NW")
        self.key_id_is_measured_label = tk.Label(self.keyid_frame, text="Is Measured? - <Bit 30>")
        self.key_id_is_measured_label.grid(row=0, column=0, sticky="W")
        self.key_id_is_measured_combo = ttk.Combobox(self.keyid_frame, width=12, height=1, state="readonly")
        self.key_id_is_measured_combo.grid(row=0, column=1, sticky = "W")
        yesnolist = ["Yes", "No"]
        self.key_id_is_measured_combo.delete(0, tk.END)
        self.key_id_is_measured_combo['values'] = yesnolist
        self.key_id_is_measured_combo.current(1)
        self.key_id_is_aes_label = tk.Label(self.keyid_frame, text="Is AES? - <Bit 31>")
        self.key_id_is_aes_label.grid(row=1, column=0, sticky="W")
        self.key_id_is_aes_combo = ttk.Combobox(self.keyid_frame, width=12, height=1, state="readonly")
        self.key_id_is_aes_combo.grid(row=1, column=1, sticky="W")
        self.key_id_is_aes_combo.delete(0, tk.END)
        self.key_id_is_aes_combo['values'] = yesnolist
        self.key_id_is_aes_combo.current(1)
        self.key_id_slot_number_label = tk.Label(self.keyid_frame, text= "Slot Number (0 to 3) - <Bits 29-24>")
        self.key_id_slot_number_label.grid(row=2, column=0, sticky="W")
        self.key_id_slot_number_text = tk.Entry(self.keyid_frame, width=12)
        self.key_id_slot_number_text.grid(row=2, column=1, sticky = "W")
        self.key_id_keyid_label = tk.Label(self.keyid_frame, text= "Key ID (0-0xffffff) - <Bits 23-0>")
        self.key_id_keyid_label.grid(row=3, column=0, sticky="W")
        self.key_id_keyid_text = tk.Entry(self.keyid_frame, width=12)
        self.key_id_keyid_text.grid(row=3, column=1, sticky = "W")
        self.key_id_compute_button = ttk.Button(self.keyid_frame, text="Compute", command=self.compute_keyid)
        self.key_id_compute_button.grid(row=5, column=0, sticky="W")
        self.key_id_result_text_label = tk.Label(self.keyid_frame, text="Result (copy/paste to TIM)")
        self.key_id_result_text_label.grid(row=4, column=0, sticky = "W")
        self.key_id_result_text = tk.Entry(self.keyid_frame, width=12)
        self.key_id_result_text.grid(row= 4, column=1, sticky="W")
        self.key_id_reverse_button = ttk.Button(self.keyid_frame, text="Reverse", command=self.compute_reverse_keyid)
        self.key_id_reverse_button.grid(row=5, column=1, sticky="W")
        self.key_id_return_tab1_button = ttk.Button(self.keyid_frame, text="Return to TIM panel", command=self.goto_tim_panel)
        self.key_id_return_tab1_button.grid(row=6, column=0, sticky="W")
        self.key_id_marker = tk.Text(self.keyid_frame, width=1, height=1)
        self.key_id_marker.grid(row=6, column=1, sticky="SE")

        # utilities panel  - sw protocol version
        self.swprot_frame = tk.LabelFrame(self.tab3, text="Compute SW Protocol Version", font='bold' )
        self.swprot_frame.grid(row=1, column=0, sticky = "NW")
        self.swprot_fw_security_label = tk.Label(self.swprot_frame, text="FW Security Version (0-63)-<Bits 26-31>")
        self.swprot_fw_security_label.grid(row=0, column=0, sticky="W")
        self.swprot_fw_security_text = tk.Entry(self.swprot_frame, width=12)
        self.swprot_fw_security_text.grid(row=0, column=1, sticky = "W")
        self.swprot_ldr_security_label = tk.Label(self.swprot_frame, text="Loader Security Version (0-63)-<Bits 20-25>")
        self.swprot_ldr_security_label.grid(row=1, column=0, sticky="W")
        self.swprot_ldr_security_text = tk.Entry(self.swprot_frame, width=12)
        self.swprot_ldr_security_text.grid(row=1, column=1, sticky="W")
        self.swprot_FW_major_label = tk.Label(self.swprot_frame, text= "FW Major Version (0-1023)<Bits 10-19>")
        self.swprot_FW_major_label.grid(row=2, column=0, sticky="W")
        self.swprot_FW_major_text = tk.Entry(self.swprot_frame, width=12)
        self.swprot_FW_major_text.grid(row=2, column=1, sticky = "W")
        self.swprot_FW_Minor_label = tk.Label(self.swprot_frame, text= "FW Minor Version (0-1023) <Bits 0-9>")
        self.swprot_FW_Minor_label.grid(row=3, column=0, sticky="W")
        self.swprot_FW_Minor_text = tk.Entry(self.swprot_frame, width=12)
        self.swprot_FW_Minor_text.grid(row=3, column=1, sticky = "W")
        self.swprot_compute_button = ttk.Button(self.swprot_frame, text="Compute", command=self.compute_swprot_version)
        self.swprot_compute_button.grid(row=5, column=0, sticky="W")
        self.swprot_result_text_label = tk.Label(self.swprot_frame, text="Result (copy/paste to TIM)")
        self.swprot_result_text_label.grid(row=4, column=0, sticky = "W")
        self.swprot_result_text = tk.Entry(self.swprot_frame, width=12)
        self.swprot_result_text.grid(row= 4, column=1, sticky="W")
        self.swprot_reverse_button = ttk.Button(self.swprot_frame, text="Reverse", command=self.reverse_compute_swprot_version)
        self.swprot_reverse_button.grid(row=5, column=1, sticky="W")
        self.swprot_return_tab1_button = ttk.Button(self.swprot_frame, text="Return to TIM panel", command=self.goto_tim_panel)
        self.swprot_return_tab1_button.grid(row=6, column=0, sticky="W")
        self.swprot_marker = tk.Text(self.swprot_frame, width=1, height=1)
        self.swprot_marker.grid(row=6, column=1, sticky="SE")

        # compress and decompress buttons
        self.compress_frame = tk.LabelFrame(self.tab3, text="LZMA Compression and Decompression", font='bold' )
        self.compress_frame.grid(row=2, column=0, sticky = "NW")
        self.lzma_compress_button = ttk.Button(self.compress_frame, text="LZMA compress a file", command = self.lzma_compress_file)
        self.lzma_compress_button.grid(row=0, column=0, sticky = "W")
        self.lzma_decompress_button = ttk.Button(self.compress_frame, text="LZMA decompress a file", command = self.lzma_decompress_file)
        self.lzma_decompress_button.grid(row=1, column=0, sticky = "W")

        # utilities panel - documentation
        self.document_frame = tk.LabelFrame(self.tab3, text = "Full Documentation", font='bold')
        self.document_frame.grid(row=0, column=1, sticky="NW", rowspan=4)
        self.document_selection_combo = ttk.Combobox(self.document_frame, width=80)
        self.document_selection_combo.grid(row=0, column=0, sticky="NW")
        self.document_selection_combo.bind("<<ComboboxSelected>>", self.show_document_subject)
        self.document_list = ["Select a topic",
                              "PSTS Overview",
                              "eHSM Architecture",
                              "Working with TIM files",
                              "TIM Instruction Mnemonics",
                              "Externally generated TIM digital signatures",
                              "Script - pst_gui.py",
                              "Script - build_tim4.py",
                              "Script - keys.py",
                              "Script - encrypt.py",
                              "Script - measure.py",
                              "Script - sign.py",
                              "Script - ext_sign.py",
                              "Script - ecc.py"]
        self.document_selection_combo['values'] = self.document_list
        self.document_selection_combo.current(0)
        self.document_text = tk.Text(self.document_frame, width = 85, height=33)
        self.document_text.grid(row=1, column=0, sticky="NW", rowspan = 4)
        self.document_text.config(bg="#193549", fg="snow", insertbackground="white")
        self.document_text.config(font=("consolas", 11), undo=True, wrap='word')
        self.document_text_scroll = ttk.Scrollbar(self.document_frame, command=self.document_text.yview)
        self.document_text_scroll.grid(row=1, column=1, sticky='nsew', rowspan=4)
        self.document_text['yscrollcommand'] = self.document_text_scroll.set

    def lzma_compress_file(self):
        outname = "compressed_file_" + tf.create_time_stamp() + ".xz"
        outfile = os.path.join(self.working_folder, outname)
        in_file = filedialog.askopenfilename()
        if not len(str(in_file)) == 0:
            if os.path.exists(in_file):
                tf.lzma_compress_file(in_file, outfile)
                self.do_popup_show_info("Created file: " + outfile)
            else:
                self.do_popup_show_error("Input file does not exist!")

    def lzma_decompress_file(self):
        outname = "decompressed_file_" + tf.create_time_stamp() + ".bin"
        outfile = os.path.join(self.working_folder, outname)
        in_file = filedialog.askopenfilename()
        if not len(str(in_file)) == 0:
            if os.path.exists(in_file):
                tf.lzma_uncompress_file(in_file, outfile)
                self.do_popup_show_info("Created file: " + outfile)
            else:
                self.do_popup_show_error("Input file does not exist!")

    def search_text(self):
        search_string = self.text_search_entry.get()
        main_text = self.main_text.get("0.0", tk.END)
        main_text_as_lines = main_text.split("\n")
        found_something = False
        results = "Analysis of Text...\n" + "Text Search...\n(Mouse-click on \"Line: N\" to move to location)\n\n"
        for i in range(0, len(main_text_as_lines)):
            if search_string.lower() in main_text_as_lines[i].lower():
                # trim the string so that it fits better
                trimmed_str = " " + main_text_as_lines[i].strip()
                found_something = True
                if len(trimmed_str) > 35:
                    displayed_line = trimmed_str[0:35] + "..."
                else:
                    displayed_line = trimmed_str
                results += "Line: " + str(i+1) + " " + displayed_line + "\n"
            else:
                pass
        if not found_something:
            results += "No matching string found!"
        self.guidance_text.config(bg="lightgrey")
        self.guidance_text.delete("0.0", tk.END)
        self.guidance_text.insert("0.0", results)

    def show_document_subject(self, event):
        subject = self.document_selection_combo.get()
        if subject == "Script - build_tim4.py":
            self.document_set_text("help_tim4")
        if subject == "Script - keys.py":
            self.document_set_text("help_keys")
        if subject == "PSTS Overview":
            self.document_set_text("help_psts_overview")
        if subject == "eHSM Architecture":
            self.document_set_text("help_ehsm")
        if subject == "TIM Instruction Mnemonics":
            self.document_set_text("help_tim_instructions")
        if subject == "Script - measure.py":
            self.document_set_text("help_measure")
        if subject == "Script - encrypt.py":
            self.document_set_text("help_encrypt")
        if subject == "Script - sign.py":
            self.document_set_text("help_sign")
        if subject == "Script - pst_gui.py":
            self.document_set_text("help_gui")
        if subject == "Externally generated TIM digital signatures":
            self.document_set_text("help_external_digital_signatures")
        if subject == "Working with TIM files":
            self.document_set_text("help_working_with_tim_files")
        if subject == "Script - ext_sign.py":
            self.document_set_text("help_ext_sign")
        if subject == "Script - ecc.py":
            self.document_set_text("help_error_correction_code")

    def check_module_versions(self):
        self.script_busy("busy")
        status, out, err = self.call_python_module(["build_timv4.py", "-about"], False)
        message = "build_timv4.py " + "\t" + out.decode("ascii")
        status, out, err = self.call_python_module(["keys.py", "-about"], False)
        message += "keys.py " + "\t\t" + out.decode("ascii")
        status, out, err = self.call_python_module(["encrypt.py", "-about"], False)
        message += "encrypt.py " + "\t" + out.decode("ascii")
        status, out, err = self.call_python_module(["sign.py", "-about"], False)
        message += "sign.py " + "\t\t" + out.decode("ascii")
        status, out, err = self.call_python_module(["ecc.py", "-about"], False)
        message += "ecc.py " + "\t\t" + out.decode("ascii")
        status, out, err = self.call_python_module(["measure.py", "-about"], False)
        message += "measure.py " + "\t" + out.decode("ascii")
        status, out, err = self.call_python_module(["ext_sign.py", "-about"], False)
        message += "ext_sign.py " + "\t" + out.decode("ascii")
        self.script_busy("idle")
        self.do_popup_show_info(message)

    def script_put_path(self):
        file_path = filedialog.askopenfilename()
        file_path = os.path.normpath(file_path)
        if not file_path == ".":
            self.script_text.insert(tk.INSERT, file_path)
        else:
            pass

    def script_put_out(self):
        file_path = filedialog.asksaveasfilename()
        file_path = os.path.normpath(file_path)
        if not file_path == ".":
            self.script_text.insert(tk.INSERT, file_path)
        else:
            pass

    def show_workflow(self, event):
        self.workflow_text.delete("0.0", tk.END)
        selected_workflow = self.workflow_combo.get()
        if selected_workflow == "eHSM - Secure-Encrypted Root TIM (TIM0) and a Generic TIM (TIM1) that contains two Firmware images":
            self.workflow_text.insert("0.0", tf.get_delimited_segment_from_helpfile("help_workflow_Sec_enc_root_and_gen_2_fw"))
        elif selected_workflow == "eHSM - Secure-Encrypted-Measured with a Root and Generic TIM with two Firmware Images":
            self.workflow_text.insert("0.0", tf.get_delimited_segment_from_helpfile("help_workflow_sec_enc_mea_root_and_gen_2_fw"))
        elif selected_workflow == "Create a compound image":
            self.workflow_text.insert("0.0", tf.get_delimited_segment_from_helpfile("help_create_compound_image"))
        else:
            pass

    def document_set_text(self, subject_str):
        self.document_text.delete("0.0", tk.END)
        self.document_text.insert("0.0", tf.get_delimited_segment_from_helpfile(subject_str))

    def handle_script(self, event):
        selected_script = self.script_select_combo.get().strip()
        if selected_script == "Generate an RSA or AES key":
            self.script_generate_rsa_aes_key()
        if selected_script == "Generate an RSA or AES key with a key hash":
            self.script_generate_rsa_aes_key_hash()
        if selected_script == "Generate an ECDSA key":
            self.script_generate_ecdsa_key()
        if selected_script == "Generate an ECDSA key with a key hash":
            self.script_generate_ecdsa_key_hash()
        if selected_script == "Convert a key":
            self.script_convert_key()
        if selected_script == "Interrogate a key":
            self.script_interrograte_key()
        if selected_script == "Build a TIMV4 binary":
            self.script_build_timv4()
        if selected_script == "Encrypt a file with AES-GCM":
            self.script_encrypt_file_gcm()
        if selected_script == "Encrypt a file with AES-CTR":
            self.script_encrypt_file_ctr()
        if selected_script == "Encrypt a file with AES-CBC":
            self.script_encrypt_file_cbc()
        if selected_script == "Encrypt a file with AES-GCM and apply an Encrypted Image Header":
            self.script_encrypt_file_gcm_header()
        if selected_script == "Encrypt a file with AES-CTR and apply an Encrypted Image Header":
            self.script_encrypt_file_ctr_header()
        if selected_script == "Encrypt a file with AES-CBC and apply an Encrypted Image Header":
            self.script_encrypt_file_cbc_header()
        if selected_script == "Encrypt a file with AES-GCM and apply the Legacy Encrypted Image Header":
            self.script_encrypt_file_gcm_header_legacy()
        if selected_script == "Encrypt a file with AES-CTR and apply the Legacy Encrypted Image Header":
            self.script_encrypt_file_ctr_header_legacy()
        if selected_script == "Encrypt a file with AES-CBC and apply the Legacy Encrypted Image Header":
            self.script_encrypt_file_cbc_header_legacy()
        if selected_script == "Measure a file and apply a Legacy Measured Image Header":
            self.script_measure_file()
        if selected_script == "Measure a file and apply the Measured Image Header with Hash Algorithm":
            self.script_measure_file_hash()
        if selected_script == "Derive a key from a CDI value":
            self.script_derive_key()
        if selected_script == "Digitally Sign a File":
            self.script_sign_file()
        if selected_script == "Digitally Sign an eHSM AUTHCmd":
            self.script_sign_authcmd()
        if selected_script == "Attach an Externally Generated Digital Signature":
            self.attach_external_signature()
        if selected_script == "Wrap (encrypt) a Raw Hex formatted AES key":
            self.wrap_hex_key()
        if selected_script == "Wrap (encrypt) a Binary formatted AES key":
            self.wrap_bin_key()
        if selected_script == "UnWrap (decrypt) a Raw Hex formatted AES key":
            self.unwrap_hex_key()
        if selected_script == "UnWrap (decrypt) a Binary formatted AES key":
            self.unwrap_bin_key()
        if selected_script == "Apply an Error Correcting CodeWord (ECC) to up to 256 bits of data":
            self.compute_ecc()

    def compute_ecc(self):
        self.script_set_help_text("help_error_correction_code")
        self.script_text.insert("0.0", "-in_file ")
        self.current_script_command = "ecc.py "

    def wrap_hex_key(self):
        self.script_set_help_text("help_keys")
        self.script_text.insert("0.0", "-key_to_wrap \n-wrapping_key ")
        self.current_script_command = "keys.py -wrap -in_format hex "

    def wrap_bin_key(self):
        self.script_set_help_text("help_keys")
        self.script_text.insert("0.0", "-key_to_wrap \n-wrapping_key ")
        self.current_script_command = "keys.py -wrap -in_format bin "

    def unwrap_hex_key(self):
        self.script_set_help_text("help_keys")
        self.script_text.insert("0.0", "-key_to_unwrap \n-wrapping_key ")
        self.current_script_command = "keys.py -unwrap -in_format hex "

    def unwrap_bin_key(self):
        self.script_set_help_text("help_keys")
        self.script_text.insert("0.0", "-key_to_unwrap \n-wrapping_key ")
        self.current_script_command = "keys.py -unwrap -in_format bin "

    def attach_external_signature(self):
        self.script_set_help_text("help_ext_sign")
        self.script_text.insert("0.0", "-in_timbin \n-in_key \n-signature_path \n-out_file ")
        self.current_script_command = "ext_sign.py "

    def script_generate_rsa_aes_key(self):
        self.script_set_help_text("help_keys")
        self.script_text.insert("0.0", "-key_type \n-bit_size ")
        self.current_script_command = "keys.py -generate "

    def script_generate_rsa_aes_key_hash(self):
        self.script_set_help_text("help_keys")
        self.script_text.insert("0.0", "-key_type \n-bit_size \n-hash ")
        self.current_script_command = "keys.py -generate "

    def script_generate_ecdsa_key(self):
        self.script_set_help_text("help_keys")
        self.script_text.insert("0.0", "-curve ")
        self.current_script_command = "keys.py -generate -key_type ecdsa "

    def script_generate_ecdsa_key_hash(self):
        self.script_set_help_text("help_keys")
        self.script_text.insert("0.0", "-curve  \n-hash ")
        self.current_script_command = "keys.py -generate -key_type ecdsa "

    def script_convert_key(self):
        self.script_set_help_text("help_keys")
        self.script_text.insert("0.0", "-in_file \n-in_format \n-out_file \n-out_format ")
        self.current_script_command = "keys.py -convert "

    def script_interrograte_key(self):
        self.script_set_help_text("help_keys")
        self.script_text.insert("0.0", "-in_file ")
        self.current_script_command = "keys.py -analyze "

    def script_build_timv4(self):
        self.script_set_help_text("help_tim4")
        self.script_text.insert("0.0", "-in_timtext ")
        self.current_script_command = "build_timv4.py -timv4 "

    def script_encrypt_file_gcm(self):
        self.script_set_help_text("help_encrypt")
        self.script_text.insert("0.0", "-in_file \n-out_file \n-in_key \n-in_aad \n-in_iv ")
        self.current_script_command = "encrypt.py -mode gcm "

    def script_encrypt_file_ctr(self):
        self.script_set_help_text("help_encrypt")
        self.script_text.insert("0.0", "-in_file \n-out_file \n-in_key \n-in_iv ")
        self.current_script_command = "encrypt.py -mode ctr "

    def script_encrypt_file_cbc(self):
        self.script_set_help_text("help_encrypt")
        self.script_text.insert("0.0", "-in_file \n-out_file \n-in_key \n-in_iv ")
        self.current_script_command = "encrypt.py -mode cbc "

    def script_encrypt_file_gcm_header(self):
        self.do_popup_show_info("The -is_l0kek parameter is optional. Remove it if necessary.")
        self.script_set_help_text("help_encrypt")
        self.script_text.insert("0.0", "-in_file \n-out_file \n-in_key \n-in_aad \n-in_iv \n-is_l0kek \n-key_id \n-token_length \n-token ")
        self.current_script_command = "encrypt.py -mode gcm -header "

    def script_encrypt_file_ctr_header(self):
        self.do_popup_show_info("The -is_l0kek parameter is optional. Remove it if necessary.")
        self.script_set_help_text("help_encrypt")
        self.script_text.insert("0.0", "-in_file \n-out_file \n-in_key \n-in_iv \n-is_l0kek \n-key_id \n-token_length \n-token ")
        self.current_script_command = "encrypt.py -mode ctr -header "

    def script_encrypt_file_cbc_header(self):
        self.do_popup_show_info("The -is_l0kek parameter is optional. Remove it if necessary.")
        self.script_set_help_text("help_encrypt")
        self.script_text.insert("0.0", "-in_file \n-out_file \n-in_key \n-in_iv \n-is_l0kek \n-key_id \n-token_length \n-token ")
        self.current_script_command = "encrypt.py -mode cbc -header "

    def script_encrypt_file_gcm_header_legacy(self):
        self.script_set_help_text("help_encrypt")
        self.script_text.insert("0.0", "-in_file \n-out_file \n-in_key \n-in_aad \n-in_iv ")
        self.current_script_command = "encrypt.py -mode gcm -header_legacy "

    def script_encrypt_file_ctr_header_legacy(self):
        self.script_set_help_text("help_encrypt")
        self.script_text.insert("0.0", "-in_file \n-out_file \n-in_key \n-in_iv ")
        self.current_script_command = "encrypt.py -mode ctr -header_legacy "

    def script_encrypt_file_cbc_header_legacy(self):
        self.script_set_help_text("help_encrypt")
        self.script_text.insert("0.0", "-in_file \n-out_file \n-in_key \n-in_iv ")
        self.current_script_command = "encrypt.py -mode cbc -header_legacy "

    def script_measure_file(self):
        self.script_set_help_text("help_measure")
        self.script_text.insert("0.0", "-in_file \n-in_key \n-hash ")
        self.current_script_command = "measure.py -measure -header nohash "

    def script_measure_file_hash(self):
        self.script_set_help_text("help_measure")
        self.script_text.insert("0.0", "-in_file \n-in_key \n-hash ")
        self.current_script_command = "measure.py -measure -header withhash "

    def script_derive_key(self):
        self.script_set_help_text("help_measure")
        self.script_text.insert("0.0", "-in_cdi \n-in_key ")
        self.current_script_command = "measure.py -derive_key "

    def script_sign_file(self):
        self.script_set_help_text("help_sign")
        self.script_text.insert("0.0", "-in_file \n-in_key \n-format \n-ds_alg \n-token_length \n-token \n-hash \n-tim_version \n-key_id ")
        self.current_script_command = "sign.py "

    def script_sign_authcmd(self):
        self.script_set_help_text("help_sign")
        self.script_text.insert("0.0", "-authcmd \n-challenge \n-in_key \n-ds_alg \n-token_length \n-token \n-hash \n-tim_version \n-key_id ")
        self.current_script_command = "sign.py -format timv4_nt "

    def script_set_help_text(self, subject_str):
        self.script_help_text.delete("0.0", tk.END)
        self.script_help_text.insert("0.0", tf.get_delimited_segment_from_helpfile(subject_str))
        self.script_text.delete("0.0", tk.END)

    def convert_csv_file_to_list(self, csv_path):
        csv_list = list()
        csv_as_string = tf.input_file_as_string(csv_path)
        csv_as_lines = csv_as_string.split("\n")
        for i in range(0, len(csv_as_lines)):
            row_as_tokens = csv_as_lines[i].split(",")
            for j in range(0, len(row_as_tokens)):
                row_as_tokens[j] = row_as_tokens[j].strip()
            csv_list.append(row_as_tokens)
        return csv_list

    def restrict_blocks_to_project(self):
        # get current listed project
        project = self.project_combo.get()
        for i in range(0, len(self.restrictions_by_project_list)):
            if self.restrictions_by_project_list[i][0] == project:
                # convert all values to integer string
                for j in range(1, len(self.restrictions_by_project_list[i])):
                    self.restrictions_by_project_list[i][j] = str(self.universal_return_string_as_int(self.restrictions_by_project_list[i][j]))
                self.extract_block_name_and_description(self.restrictions_by_project_list[i], True)
                self.do_popup_show_info("Successfully set TIM Block Template selection to: " + project)
            else:
                pass

    def populate_tim_block_control(self):
        self.template_choice['values'] = self.block_template_list
        self.template_choice.current(0)

    def reset_block_list_to_default(self):
        self.extract_block_name_and_description("", False)
        self.project_combo.current(0)
        self.do_popup_show_info("Sucessfully reset TIM Block selection to show all blocks.")

    def extract_block_name_and_description(self, restricted_list, is_restricted):
        self.template_choice.set("")
        self.block_template_list.clear()
        entry = ""
        description_offset = 0
        if not is_restricted:
            for i in range(0, len(self.keyword_list)):
                if self.keyword_list[i][1] in ["B", "C"]:
                    description_offset = int(self.keyword_list[i][4]) + 4 + 2
                    entry = self.keyword_list[i][0] + " - " + self.keyword_list[i][description_offset]
                    self.block_template_list.append(entry)
        else:
            for i in range(0, len(self.keyword_list)):
                if self.keyword_list[i][1] in ["B", "C"]:
                    if self.keyword_list[i][3] in restricted_list:
                        description_offset = int(self.keyword_list[i][4]) + 4 + 2
                        entry = self.keyword_list[i][0] + " - " + self.keyword_list[i][description_offset]
                        self.block_template_list.append(entry)
        self.populate_tim_block_control()

    def get_params_from_script_text(self):
        # remove line endings and turn into a string
        new_params = ""
        full_text = self.script_text.get("0.0", tk.END)
        full_text_as_lines = full_text.split("\n")
        for i in range(0, len(full_text_as_lines)):
            new_params += full_text_as_lines[i].strip() + " "
        return new_params

    def fill_script_command_entry(self, command_line):
        self.command_line_entry.delete(0, tk.END)
        full_command = "python " + command_line
        self.command_line_entry.insert(0, full_command)

    def get_help_on_parameter(self, event):
        line_as_tokens = tf.split_by_whitespace(self.script_text.get("insert linestart", "insert lineend"))
        search_word = line_as_tokens[0].strip()
        self.move_to_script_parameter_help(search_word)

    def move_to_script_parameter_help(self, search_word):
        help_text = self.script_help_text.get("0.0", tk.END)
        help_text_as_lines = help_text.split("\n")
        for i in range(0, len(help_text_as_lines)):
            if search_word in help_text_as_lines[i]:
                line = str(i) + ".0"
                self.script_help_text.see(line)

    def get_cursor_position(self, event):
        #if event == "<Button-1>":
        #print(str(event))
        #print (str(self.main_text.index(tk.INSERT) + " " + self.main_text.get("insert linestart", "insert lineend")) )
        self.main_text.config(blockcursor=False)
        info_string = ""
        line_as_tokens = tf.split_by_whitespace(self.main_text.get("insert linestart", "insert lineend"))
        position = str(self.main_text.index(tk.INSERT))
        position_tokens = position.split(".")
        line_number = position_tokens[0]
        info_string += "At line number: " + line_number + "\n\n"
        keyword = line_as_tokens[0].strip().lower()
        for i in range(0, len(self.keyword_list)):
            if keyword == self.keyword_list[i][0]:
                keyword_type = self.keyword_list[i][1]
                if keyword_type == "I":
                    info_string += "Instruction\n\n"
                    info_string += keyword + "\n\n"
                    info_string += self.keyword_list[i][5]
                elif keyword_type == "K":
                    info_string += "Keyword\n\n"
                    info_string += keyword + "\n\n"
                    info_string += self.keyword_list[i][4]
                elif keyword_type in ["B","C"]:
                    offset_int = int(self.keyword_list[i][4])
                    info_string += "TIM Block\n\n"
                    info_string += keyword + "\n\n"
                    info_string += self.keyword_list[i][6+offset_int]
                    info_string += self.keyword_list[i][7+offset_int]
                    info_string += "\n\nASCII=" + self.keyword_list[i][2] + " ,OPCODE=" + hex(int(self.keyword_list[i][3]))
                elif keyword_type == "D":
                    info_string += "Directive\n\n"
                    info_string += keyword + "\n\n"
                    info_string += self.keyword_list[i][5]
                elif keyword_type == "M":
                    info_string += "Modifier\n\n"
                    info_string += keyword + "\n\n"
                    info_string += self.keyword_list[i][4]
                elif keyword_type == "L":
                    info_string += "Left Brace\n\n"
                    info_string += "Delimits the contents of a TIM block.\nMust be on a line by itself."
                elif keyword_type == "R":
                    info_string += "Right Brace\n\n"
                    info_string += "Delimits the contents of a TIM block.\nMust be on a line by itself."
        self.guidance_text.delete("1.0", tk.END)
        self.guidance_text.config(bg = "lightgray")
        self.guidance_text.insert("1.0", info_string)

    def script_busy(self, state):
        if state == "busy":
            self.script_busy_text.config(bg="RED", fg="white")
            self.script_busy_text.delete(0, tk.END)
            self.script_busy_text.insert(0, "Working...")
            self.window.update()
        else:
            self.script_busy_text.config(bg="GREEN", fg="white")
            self.script_busy_text.delete(0, tk.END)
            self.script_busy_text.insert(0, "Idle")
            self.window.update()

    def main_busy(self, state):
        if state == "busy":
            self.main_busy_text.config(bg="RED", fg="white")
            self.main_busy_text.delete(0, tk.END)
            self.main_busy_text.insert(0, "Working...")
            self.window.update()
        else:
            self.main_busy_text.config(bg="GREEN", fg="white")
            self.main_busy_text.delete(0, tk.END)
            self.main_busy_text.insert(0, "Idle")
            self.window.update()

    def execute_script(self):
        self.script_busy("busy")
        full_command_as_tokens = list()
        full_command = self.current_script_command + " " + self.get_params_from_script_text()
        #create a list from the string and use it to execute the script
        full_command_as_tokens = full_command.split(" ")
        status, out, err = self.call_python_module(full_command_as_tokens, True)
        message = out.decode("ascii") + "\n" + err.decode("ascii") + "\n"
        self.script_results_text.delete("0.0", tk.END)
        self.script_results_text.insert("0.0", message)
        self.command_line_entry.config(state = 'normal')
        self.fill_script_command_entry(str(full_command))
        self.command_line_entry.config(state = 'readonly')
        self.script_busy("idle")

    def set_text_viewers(self, bg_color, fg_color, cursor_color):
        self.main_text.config(bg=bg_color, fg=fg_color, insertbackground=cursor_color)
        self.script_results_text.config(bg=bg_color, fg=fg_color, insertbackground=cursor_color)
        self.script_help_text.config(bg=bg_color, fg=fg_color, insertbackground=cursor_color)
        self.script_text.config(bg=bg_color, fg=fg_color, insertbackground=cursor_color)
        self.document_text.config(bg=bg_color, fg=fg_color, insertbackground=cursor_color)
        self.workflow_text.config(bg=bg_color, fg=fg_color, insertbackground=cursor_color)
        self.text_search_entry.config(bg=bg_color, fg=fg_color, insertbackground = cursor_color)

    def set_main_text_scheme(self, event):
        scheme = self.set_color_combo.get()
        if scheme == "Black on White":
            self.set_text_viewers("white", "black", "red")
        elif scheme == "Pink Madness":
            self.set_text_viewers("pink", "maroon", "maroon")
        elif scheme == "Desert Sand":
            self.set_text_viewers("darkgoldenrod4", "antiquewhite1", "orange")
        elif scheme == "White on Black":
            self.set_text_viewers("black", "white", "yellow")
        elif scheme == "White on Gray":
            self.set_text_viewers("darkslategrey", "white", "orange")
        elif scheme == "White on Red":
            self.set_text_viewers("#500000", "white", "yellow")
        elif scheme == "White on Blue":
            self.set_text_viewers("blue4", "white", "yellow")
        elif scheme == "Black on Gray":
            self.set_text_viewers("gray90", "black", "red")
        elif scheme == "Gold on Green":
            self.set_text_viewers("#005000", "gold", "red")
        elif scheme == "Navajo":
            self.set_text_viewers("saddlebrown", "antiquewhite1", "gold")
        elif scheme == "Royal":
            self.set_text_viewers("purple4", "gold", "white")
        elif scheme == "Cobalt":
            self.set_text_viewers("#193549", "snow", "white")

    def add_block_template(self):
        # get the string in the combo
        selected_block = self.template_choice.get()
        selected_block_as_tokens = tf.split_by_whitespace(selected_block)
        block_name = selected_block_as_tokens[0]
        elements_block = ""
        block_text = ""
        for i in range(0, len(self.keyword_list)):
            block_text = ""
            if block_name == self.keyword_list[i][0]:
                num_elements = int(self.keyword_list[i][4])
                for j in range(5, 5+num_elements):
                    elements_block += "\t" + self.keyword_list[i][j] + " \n"
                block_text = block_name + "\n" + "{\n" + elements_block + "}\n"
                break
        text_at_insert = self.main_text.get("insert linestart", "insert lineend")
        if not text_at_insert == "":
            self.do_popup_show_error("Non-empty line at insert position. Please set cursor to empty line and try again.")
        else:
            self.main_text.insert(tk.INSERT, block_text)

    def populate_tim_templates_selection(self):
        tim_template_list = ["eHSM Root Secure Template",
                             "eHSM Root Secure-Encrypted Template",
                             "eHSM Root Secure-Encrypted-Measured Template",
                             "eHSM Generic Secure Template",
                             "eHSM Generic Secure-Encrypted Template",
                             "eHSM Generic Secure-Encrypted-Measured Template",
                             "Example of TIM Instructions usage"]

        self.file_template_choice['values'] = tim_template_list
        self.file_template_choice.current(0)

    def add_file_template_check(self):
        # make sure we don't overwrite some work
        current_work = self.main_text.get("0.0", tk.END)
        if not current_work.strip() == "":
            answer = self.do_popup_ask_yes_no("Do you want to overwrite the current text in the window?")
            if answer == "yes":
                self.main_text.delete("0.0", tk.END)
                self.add_file_template()
            else:
                pass
        else:
            self.add_file_template()

    def add_file_template(self):
        self.current_file_text.delete(0, tk.END)
        current_selection = self.file_template_choice.get()
        if current_selection == "eHSM Root Secure Template":
            self.main_text.insert("0.0", tf.get_delimited_segment_from_helpfile("help_template_root_secure"))
        elif current_selection == "eHSM Root Secure-Encrypted Template":
            self.main_text.insert("0.0", tf.get_delimited_segment_from_helpfile("help_template_root_secure_encrypted"))
        elif current_selection == "eHSM Root Secure-Encrypted-Measured Template":
            self.main_text.insert("0.0", tf.get_delimited_segment_from_helpfile("help_template_root_secure_encrypted_measured"))
        elif current_selection == "eHSM Generic Secure Template":
            self.main_text.insert("0.0", tf.get_delimited_segment_from_helpfile("help_template_secure"))
        elif current_selection == "eHSM Generic Secure-Encrypted Template":
            self.main_text.insert("0.0", tf.get_delimited_segment_from_helpfile("help_template_secure_encrypted"))
        elif current_selection == "eHSM Generic Secure-Encrypted-Measured Template":
            self.main_text.insert("0.0", tf.get_delimited_segment_from_helpfile("help_template_secure_encrypted_measured"))
        elif current_selection == "Example of TIM Instructions usage":
            self.main_text.insert("0.0", tf.get_delimited_segment_from_helpfile("help_tim_instruction_example"))
        else:
            pass

    def open_tim_file(self):
        answer = "yes"
        #print(str(len(self.main_text.get("0.0", tk.END))))
        if len(self.main_text.get('0.0', tk.END)) > 1:
            answer = self.do_popup_ask_yes_no("Are you sure you want to replace the current TIM text?")
        if answer == "yes":
            tim_file_path = filedialog.askopenfilename()
            if os.path.exists(tim_file_path):
                self.main_busy("busy")
                try:
                    tim_file_as_string = tf.input_file_as_string(tim_file_path)
                    self.main_text.delete('0.0', tk.END)
                    self.main_text.insert('0.0', tim_file_as_string)
                    self.current_file_text.delete(0, tk.END)
                    self.current_file_text.insert(0, tim_file_path)
                except UnicodeDecodeError:
                    self.do_popup_show_error("Unable to open. May be a binary file.")
            else:
                pass
        self.main_busy("idle")

    def save_tim_file(self):
        self.main_busy("busy")
        current_filename = self.current_file_text.get()
        if not current_filename == "":
            tf.output_string_as_file(self.main_text.get("0.0", tk.END), current_filename)
            self.do_popup_show_info("Saved: " + current_filename)
        else:
            self.save_as_tim_file()
        self.main_busy("idle")

    def save_as_tim_file(self):
        self.main_busy("busy")
        full_text = self.main_text.get("0.0", tk.END)
        outfile = filedialog.asksaveasfile()
        if not outfile == None:
            outfile.write(full_text)
            outfile.close()
            self.current_file_text.delete(0, tk.END)
            self.current_file_text.insert(0, outfile.name)
        self.main_busy("idle")

    def build_as_tim_binary(self):
        self.main_busy("busy")
        # collect the current tim text
        self.guidance_text.delete("0.0", tk.END)
        outfile = filedialog.asksaveasfilename()
        outfile = os.path.normpath(outfile)
        if not outfile == None:
            self.guidance_text.config(bg="lightgray")
            self.guidance_text.insert("0.0", "Working...\n")
            self.window.update()
            tim_text = self.main_text.get("0.0", tk.END)
            temp_file_name = "temp_tim_text_descriptor.txt"
            temp_file_path = os.path.join(self.working_folder, temp_file_name)
            tf.output_string_as_file(tim_text, temp_file_path)
            self.guidance_text.insert(tk.INSERT, "Created Temporary TIM Text File at: " + temp_file_path + "\n")
            self.window.update()
            parameter_list = ["build_timv4.py", "-timv4", "-in_timtext", temp_file_path, "-output_file", outfile]
            status = self.call_python_module(parameter_list, False)
            self.guidance_text.insert(tk.INSERT, status)
        self.main_busy("idle")

    def precheck_for_errors(self):
        main_text = self.main_text.get("0.0", tk.END)
        if len(main_text.strip()) == 0:
            self.do_popup_show_info("Unable to perform error checking on blank text.")
        else:
            self.check_for_errors()

    def check_for_errors(self):
        self.main_busy("busy")

        #self.do_popup_show_info("I'm sorry!\nThis feature is in progress and not available at this time.")
        '''
            - check for proper blocks for each of the eHSM boot modes.
            - Check that manifest IDs are in the range of 0 - 3
        '''

        messages_string = "Analysis of Text...\n(Mouse-click on \"Line: N\" to move to error)\n\n"
        error_count = 0
        warning_count = 0
        must_contain = list()
        should_contain = list()
        must_not_contain = list()
        self.guidance_text.delete("0.0", tk.END)
        keywords_set = self.create_keyword_set()
        keywords_list = list(keywords_set)
        tim_text = self.main_text.get("0.0", tk.END)
        tim_text_as_lines = tim_text.split("\n")
        # Check for empty values at keywords
        for j in range(0, len(tim_text_as_lines)):
            tim_lines_as_tokens = tf.split_by_whitespace(tim_text_as_lines[j])
            tim_line_keyword = tim_lines_as_tokens[0]
            for i in range(0, len(keywords_list)):
                if keywords_list[i] == tim_line_keyword.lower():
                    line_as_tokens = tf.split_by_whitespace(tim_text_as_lines[j])
                    if len(line_as_tokens) < 2:
                        error_count += 1
                        messages_string += "Line: " + str(j+1) + " " + keywords_list[i] + " has no value assigned!\n"

        # check for header block
        found_header = False
        if "header:" in tim_text.lower():
                found_header = True
        if not found_header:
            messages_string += "Fatal Error: No Header Block in TIM Text!\n"
            error_count += 1

        # check for too many of some blocks .
        num_datablocks = 0
        num_signatures = 0
        num_headers = 0

        for i in range(0, len(tim_text_as_lines)):
            line_as_tokens = tf.split_by_whitespace(tim_text_as_lines[i])
            if len(line_as_tokens) > 0:
                if line_as_tokens[0].lower() == "datablock:":
                    num_datablocks += 1
                elif line_as_tokens[0].lower() in ["timdigitalsignature:", "timdigitalsignaturenotoken:"]:
                    num_signatures += 1
                elif line_as_tokens[0].lower() == "header:":
                    num_headers += 1
                else:
                    pass
            else:
                pass
        if num_datablocks > 1:
            messages_string += "Fatal Error: More than 1 tim data block has been found."
            error_count += 1
        if num_signatures > 1:
            messages_string += "Fatal Error: More than 1 tim signature block has been found."
            error_count += 1
        if num_headers > 1:
            messages_string += "Fatal Error: More than 1 tim header block has been found."
            error_count += 1

        # check for possible typos and extraneous text
        # create a list of all possible valid keywords including curlys
        all_keywords = list()
        for i in range(0, len(self.keyword_list)):
            all_keywords.append(self.keyword_list[i][0])
        for i in range(0, len(tim_text_as_lines)):
            # remove comments on the line
            theline = tf.remove_comments(tim_text_as_lines[i], ";")
            if len(theline) > 0:
                theline_as_tokens = tf.split_by_whitespace(theline)
                if not theline_as_tokens[0].lower() in all_keywords:
                    messages_string += "Line: " + str(i+1) + " " + "Unknown keyword: " + str(theline_as_tokens[0] + "\n")
                    error_count += 1

        # check for unmatched curly braces
        tim_text_no_comments = tf.remove_all_comments(tim_text)
        left_curly_num = tim_text_no_comments.count("{")
        right_curly_num = tim_text_no_comments.count("}")
        if not left_curly_num == right_curly_num:
            messages_string += "Unmatched curly braces! {= " + str(left_curly_num) + "   }= " + str(right_curly_num) + "\n"
            error_count += 1

        # Since we have a header and the trusted value should be set,
        # check if eHSM mode has been given and check for proper blocks
        if found_header:
            for i in range(0, len(tim_text_as_lines)):
                if "trusted:" in tim_text_as_lines[i].lower():
                    trusted_string = tf.get_value_of_keyword_from_block(tim_text_as_lines[i], "trusted:")
                else:
                    pass
        else:
            trusted_string = "None"


        if trusted_string.lower() in ["secure","secure_encrypted","secure_encrypted_measured","root_secure","root_secure_encrypted","root_secure_encrypted_measured"]:
            # check for proper blocks
            if trusted_string.lower() == "secure":
                must_contain = ["header:","timdigitalsignaturenotoken:"]
                should_contain =["rsakeytoken:","eckeytoken:","loadimage:"]
                must_not_contain =["timdigitalsignature:","rsakey:","eckey:","aeskey:","manifesttokenvar:"]

            elif trusted_string.lower() == "root_secure":
                must_contain = ["header:","timdigitalsignaturenotoken:"]
                should_contain =["rsakeytoken:","eckeytoken:","manifesttokenvar:"]
                must_not_contain =["timdigitalsignature:","rsakey:","eckey:","aeskey:","loadimage:", "loadcompoundimage:"]

            elif trusted_string.lower() == "secure_encrypted":
                must_contain = ["header:","timdigitalsignaturenotoken:", "aeskeytoken:"]
                should_contain =["rsakeytoken:","eckeytoken:","loadimage:", "loadcompoundimage:"]
                must_not_contain =["timdigitalsignature:","rsakey:","eckey:","aeskey:","manifesttokenvar:"]

            elif trusted_string.lower() == "root_secure_encrypted":
                must_contain = ["header:","timdigitalsignaturenotoken:", "aeskeytoken:","manifesttokenvar:"]
                should_contain =["rsakeytoken:","eckeytoken:"]
                must_not_contain =["timdigitalsignature:","rsakey:","eckey:","aeskey:", "loadimage:", "loadcompoundimage:"]

            elif trusted_string.lower() == "secure_encrypted_measured":
                must_contain = ["header:","timdigitalsignaturenotoken:"]
                should_contain =["rsakeytoken:","eckeytoken:","loadimage:", "loadcompoundimage:"]
                must_not_contain =["timdigitalsignature:","manifesttokenvar:","rsakey:","eckey:","aeskey:"]

            elif trusted_string.lower() == "root_secure_encrypted_measured":
                must_contain = ["header:","timdigitalsignaturenotoken:", "manifesttokenvar:"]
                should_contain =["rsakeytoken:","eckeytoken:"]
                must_not_contain =["timdigitalsignature:","rsakey:","eckey:","aeskey:", "loadimage:", "loadcompoundimage:"]
            else:
                pass

            # do the eHSM report
            messages_string += "\nChecking eHSM compliance for: " + trusted_string + "\n"
            for i in range(0, len(must_contain)):
                message = self.check_block_exists(tim_text, must_contain[i])
                if message == " Missing":
                    messages_string += "ERROR: TIM Block: " + must_contain[i] + " is required."
                    error_count += 1
                else:
                    pass

            messages_string += "\nShould contain one or more of:\n"
            missing_should_block = True
            for i in range(0, len(should_contain)):
                message = self.check_block_exists(tim_text, should_contain[i])
                messages_string += "\t" + should_contain[i] + " " + message + "\n"
                if message == " OK":
                    missing_should_block = False
            if missing_should_block:
                messages_string += "\nPossible Error: No optional blocks found!"
                error_count += 1

            for i in range(0, len(must_not_contain)):
                message, line_num_str = self.check_block_does_not_exist(tim_text, must_not_contain[i])
                #messages_string += "\t" + must_not_contain[i] + " " + message + "\n"
                if str(message) == " Possible Error":
                    error_count += 1
                    messages_string += "\nLine: " + line_num_str + " Must not contain: " + must_not_contain[i] + "\n"

            # look for a manifest and ensure it has a value from 0 to 3
            for i in range(0, len(tim_text_as_lines)):
                if not ";" in tim_text_as_lines[i]:
                    if "manifestid:" in tim_text_as_lines[i].lower():
                        manid_string = tf.get_value_of_keyword_from_block(tim_text_as_lines[i], "manifestid:")
                        if len(manid_string.strip()) > 0:
                            manid_int = self.universal_return_string_as_int(manid_string)
                            if manid_int > 3:
                                messages_string += "\nLine: " + str(i+1) + " Non-compliant manifestid value. Must be 0-3.\n"
                                error_count += 1
                            else:
                                pass
                        else:
                            pass
                else:
                    pass

            # check for proper links of instruction blocks to function blocks
            # collect the calls to functions and function indexes and check for missing each way.
            list_of_calls = list()
            list_of_functions = list()
            for i in range (0, len(tim_text_as_lines)):
                line_as_tokens = tf.split_by_whitespace(tim_text_as_lines[i])
                if line_as_tokens[0].lower() == "call:":
                    list_of_calls.append(self.universal_return_string_as_int(line_as_tokens[1]))
                if line_as_tokens[0].lower() == "functionindex:":
                    list_of_functions.append(self.universal_return_string_as_int(line_as_tokens[1]))
                else:
                    pass
            for i in range(0, len(list_of_calls)):
                if not list_of_calls[i] in list_of_functions:
                    messages_string += "\nError: A call to functionindex: " + str(list_of_calls[i]) + " has been made but no function block exists with that index\n"
                    error_count += 1
            for i in range(0, len(list_of_functions)):
                if not list_of_functions[i] in list_of_calls:
                    messages_string += "\nError: A FunctionIndex: " + str(list_of_functions[i]) + " has been declared with no Instruction Block call to it.\n"
                    error_count += 1

            # dump key ids and try to check for compliance to eHSM
            messages_string +="\n\nExpanding Key IDs for your inspection.\nTHESE ARE NOT ERRORS\n\n"
            for i in range(0, len(tim_text_as_lines)):
                if "keyid:" in tim_text_as_lines[i].lower():
                    if not ";" in tim_text_as_lines[i]:
                        keyid_str = tf.get_value_of_keyword_from_block(tim_text_as_lines[i], "keyid:")
                        try:
                            if len(keyid_str.strip()) > 0:
                                keyid_int = self.universal_return_string_as_int(keyid_str)
                                measured_bit = (keyid_int & 1 << 30) >> 30
                                aes_bit = (keyid_int & 1 << 31) >> 31
                                slot_num = (keyid_int & (0x3f << 24)) >> 24
                                keyid = keyid_int & 0xffffff
                                messages_string += "\nLine: " + str(i+1) + " KeyID = " + keyid_str + "\n"
                                messages_string += "\tIs Measured bit set to: " + str(measured_bit) + "\n"
                                messages_string += "\tIs AES key bit set to: " + str(aes_bit) + "\n"
                                messages_string += "\tSlot number is set to: " + str(slot_num) + "\n"
                                messages_string += "\t24-bit Key ID is set to: " + hex(keyid)
                        except:
                            messages_string += "\nLine: " + str(i+1) + " KeyID is invalid: " + keyid_str + "\n"
                    else:
                        pass

        else:
            messages_string += "\nNo valid eHSM indicator!\nNot checking for eHSM compliance.\n"


        # print summary to guidance
        messages_string = "Number of Errors: " + str(error_count) + "\nNumber of Warnings: " + str(warning_count) + "\n\n" + messages_string
        if error_count > 0:
            self.do_popup_show_info("There were " + str(error_count) + " errors found!\nThis script does not duplicate error checking done inside the build_timv4.py script, which means that there may be other errors discovered during that script execution.\n\nIf you believe these errors are not really errors, you may attempt to build the TIM binary anyway. This Errors-Check will not inhibit a call to the build script.")
            self.guidance_text.config(bg="pink")
        else:
            self.do_popup_show_info("Congratulations! There were " + str(error_count) + " errors found!\nThis script does not duplicate error checking done inside the build_timv4.py script, which means that there may be other errors discovered during that script execution.")
            self.guidance_text.config(bg="lightgray")

        self.guidance_text.insert("0.0", messages_string)
        self.main_busy("idle")

    def check_block_exists(self, in_tim_text, blockname):
        return_message = " Missing"
        text_as_lines = in_tim_text.split("\n")
        for i in range(0, len(text_as_lines)):
            if not ";" in text_as_lines[i]:
                line_as_tokens = tf.split_by_whitespace(text_as_lines[i])
                if line_as_tokens[0].lower() == blockname.lower():
                    return_message = " OK"
                    break
                else:
                    pass
            else:
                pass
        return return_message

    def check_block_does_not_exist(self, in_tim_text, blockname):
        return_message = " OK"
        return_line = "0"
        text_as_lines = in_tim_text.split("\n")
        for i in range(0, len(text_as_lines)):
            line_as_tokens = tf.split_by_whitespace(text_as_lines[i])
            if line_as_tokens[0].strip().lower() == blockname.lower():
                return_message = " Possible Error"
                return_line = str(i + 1)
                break
            else:
                pass
        return return_message, return_line

    def move_to_error(self, event):
        # bypass this function if not displaying the list of errors
        error_text = self.guidance_text.get("0.0", tk.END)
        if "Analysis of Text..." in error_text:
            # parse the line and move to the line position in main text
            line_at_click = self.guidance_text.get("insert linestart", "insert lineend")
            line_as_tokens = tf.split_by_whitespace(line_at_click)
            if line_as_tokens[0] == "Line:":
                line_number_token = line_as_tokens[1].replace(":","")
                line_number_str = line_number_token
                self.main_text.focus()
                self.main_text.mark_set(tk.INSERT, line_number_str + ".0")
                # get length of line
                line_in_main = self.main_text.get("insert linestart", "insert lineend")
                length_line_in_main = len(line_in_main)
                self.main_text.mark_set(tk.INSERT, line_number_str + "." + str(length_line_in_main))
                self.main_text.see(line_number_str + "." + str(length_line_in_main))
                self.main_text.config(blockcursor=True)
                #self.main_text.index(line_number_str)
            else:
                self.do_popup_show_info("Unable to move to error location!")
        else:
            pass

    def create_keyword_set(self):
        keyword_list = set()
        for i in range(0, len(self.keyword_list)):
            if self.keyword_list[i][1] == "B":
                num_keywords = int(self.keyword_list[i][4])
                for j in range(5, num_keywords + 5):
                    keyword_list.add(self.keyword_list[i][j])
        return keyword_list

    def call_python_module(self, parameter_list, quiet_bool):
        if sys.platform == "win32":
            parameter_list.insert(0, "python")
        elif sys.platform == "linux":
            parameter_list.insert(0, "python3")
        parameter_list = list(filter(None, parameter_list))
        proc = subprocess.Popen(parameter_list, stdout=subprocess.PIPE, stderr=subprocess.PIPE)
        stdout, stderr = proc.communicate()
        return proc.returncode, stdout, stderr

    def goto_keyid_compute_panel(self):
        self.tab_control.select(self.tab3)
        self.key_id_is_measured_combo.focus()
        self.key_id_marker.config(bg="orange")

    def clear_tab_markers(self, event):
        tab = event.widget.tab('current')['text']
        if not tab == 'Utilities':
            self.key_id_marker.config(bg="lightgray")
            self.swprot_marker.config(bg="lightgray")

    def goto_swprot_compute_panel(self):
        self.tab_control.select(self.tab3)
        self.swprot_fw_security_text.focus()
        self.swprot_marker.config(bg="orange")

    def goto_tim_panel(self):
        self.key_id_marker.config(bg="lightgray")
        self.swprot_marker.config(bg="lightgray")
        self.tab_control.select(self.tab1)

    def compute_keyid(self):
        self.key_id_marker.config(bg="lightgray")
        result_int = 0
        slot_num_int = 0
        key_id_int = 0
        has_error = False
        is_measured = self.key_id_is_measured_combo.get().strip()
        is_aes = self.key_id_is_aes_combo.get().strip()
        self.key_id_marker.config(bg="lightgray")
        if len(self.key_id_slot_number_text.get().strip()) > 0:
            slot_num_int = self.universal_return_string_as_int(self.key_id_slot_number_text.get().strip())
        else:
            self.do_popup_show_error("Please enter a value for slot number!")
            has_error = True
        if len(self.key_id_keyid_text.get().strip()) > 0:
            key_id_int = self.universal_return_string_as_int(self.key_id_keyid_text.get().strip())
        else:
            self.do_popup_show_error("Please enter a value for key ID!")
            has_error = True
        if is_measured == "Yes":
            result_int += 1 << 30
        else:
            result_int += 0 << 30
        if is_aes == "Yes":
            result_int += 1 << 31
        else:
            result_int += 0 << 31
        result_int += slot_num_int << 24
        result_int += key_id_int
        if slot_num_int == key_id_int == 0:
            self.do_popup_show_error("Both Slot Number and Key ID cannot be 0")
            has_error = True
        if not has_error:
            self.put_numeric_in_entry(self.key_id_result_text, result_int)
        else:
            self.do_popup_show_error("Errors in dialog prevents computation of a Key ID.")


    def compute_reverse_keyid(self):
        self.key_id_marker.config(bg="lightgray")
        has_error = False
        keyid_int = 0
        self.key_id_marker.config(bg="lightgray")
        result_int = self.key_id_result_text.get().strip()
        if not len(result_int) == 0:
            keyid_int = self.universal_return_string_as_int(self.key_id_result_text.get())
        else:
            self.do_popup_show_error("Please enter a numeric value in the result entry!")
            has_error = True

        if not has_error:
            # get the measured Bit
            measured_bit = (keyid_int & 1 << 30) >> 30
            if measured_bit == 1:
                self.key_id_is_measured_combo.current(0)
            else:
                self.key_id_is_measured_combo.current(1)
            # get the AES Bit
            aes_bit = (keyid_int & 1 << 31) >> 31
            if aes_bit == 1:
                self.key_id_is_aes_combo.current(0)
            else:
                self.key_id_is_aes_combo.current(1)
            #get the slot_num
            slot_num = (keyid_int & (0x3f << 24)) >> 24
            self.put_numeric_in_entry(self.key_id_slot_number_text, slot_num)
            #get the key id
            keyid = keyid_int & 0xffffff
            self.put_numeric_in_entry(self.key_id_keyid_text, keyid)

    def compute_swprot_version(self):
        result_int = 0
        fw_version_int = 0
        ldr_version_int = 0
        major_version_int = 0
        minor_version_int = 0
        has_error = False

        if len(self.swprot_fw_security_text.get().strip()) > 0:
            fw_version_int = self.universal_return_string_as_int(self.swprot_fw_security_text.get().strip())
        else:
            self.do_popup_show_error("Please enter a value for the FW Security Version!")
            has_error = True

        if len(self.swprot_ldr_security_text.get().strip()) > 0:
            ldr_version_int = self.universal_return_string_as_int(self.swprot_ldr_security_text.get().strip())
        else:
            self.do_popup_show_error("Please enter a value for the Loader Security Version!")
            has_error = True

        if len(self.swprot_FW_major_text.get().strip()) > 0:
            major_version_int = self.universal_return_string_as_int(self.swprot_FW_major_text.get().strip())
        else:
            self.do_popup_show_error("Please enter a value for the FW Major Version!")
            has_error = True

        if len(self.swprot_FW_Minor_text.get().strip()) > 0:
            minor_version_int = self.universal_return_string_as_int(self.swprot_FW_Minor_text.get().strip())
        else:
            self.do_popup_show_error("Please enter a value for the FW Minor Version!")
            has_error = True

        self.swprot_marker.config(bg="lightgray")

        result_int += fw_version_int << 26
        result_int += ldr_version_int << 20
        result_int += major_version_int << 10
        result_int += minor_version_int

        if not has_error:
            self.put_numeric_in_entry(self.swprot_result_text, result_int)
        else:
            self.do_popup_show_error("Errors in dialog prevents computation of a SW Protocol Version.")

    def reverse_compute_swprot_version(self):
        self.swprot_marker.config(bg="lightgray")
        has_error = False
        swprot_result = self.swprot_result_text.get().strip()
        if len(swprot_result) == 0:
            self.do_popup_show_error("Please enter a numeric value into the result entry!")
            has_error = True
        if not has_error:
            swprot_result_int = self.universal_return_string_as_int(swprot_result)
            self.swprot_marker.config(bg="lightgray")
            fw_version_int = (swprot_result_int & (63 << 26)) >> 26
            self.put_numeric_in_entry(self.swprot_fw_security_text, fw_version_int)
            ldr_version_int = (swprot_result_int & (63 << 20)) >> 20
            self.put_numeric_in_entry(self.swprot_ldr_security_text, ldr_version_int)
            major_version_int = (swprot_result_int & (1023 << 10)) >> 10
            self.put_numeric_in_entry(self.swprot_FW_major_text, major_version_int)
            minor_version_int = swprot_result_int & 1023
            self.put_numeric_in_entry(self.swprot_FW_Minor_text, minor_version_int)

    def put_numeric_in_entry(self, entry_control, numeric_value):
        entry_control.delete(0, tk.END)
        num_val_as_string = str(numeric_value)
        numeric_value_int = self.universal_return_string_as_int(num_val_as_string)
        entry_control.insert(0, str(hex(numeric_value_int)))

    def universal_return_string_as_int(self, input_string):
        '''
        Return an integer representing a numeric string that is
            specified as either hex or decimal. Assumes the hex contains a "0x" at the beginning.
        '''
        # if base 10 or hex convert to an integer first
        input_string = str(input_string) # just in case someone hands it a real integer
        input_string = input_string.lower().strip()
        if len(input_string) == 0:
            self.do_popup_show_error("Null string cannot be converted to integer:")
        if input_string[0:2] == "0x":
            intvalue = int(input_string, 16)
        else:
            intvalue = int(input_string, 10)
        return intvalue

    def on_closing(self):
        # if there is text in the main window, make sure that it's saved.
        current_text = self.main_text.get("0.0", tk.END)
        if not current_text.strip() == "":
            # if the file was loaded or saved previously, then confirm it's identical to the current file
            last_filename =  self.current_file_text.get()
            if not last_filename == "":
                save_file_text = tf.input_file_as_string(last_filename)
                if not current_text == save_file_text:
                    answer = self.do_popup_ask_yes_no("File is not saved!\nAre you sure you want to exit?")
                    if answer == "yes":
                        self.window.destroy()
                else:
                    self.window.destroy()
            else:
                answer = self.do_popup_ask_yes_no("File is not saved!\nAre you sure you want to exit?")
                if answer == "yes":
                    self.window.destroy()
                else:
                    pass
        else:
            self.window.destroy()

    def do_popup_show_info(self, message):
        messagebox.showinfo("Information", message)

    def do_popup_show_error(self, message):
        messagebox.showerror("Error", message)

    def do_popup_ask_yes_no(self, question):
        answer = messagebox.askyesnocancel("Question", question)
        if answer == True:
            return "yes"
        elif answer == False:
            return "no"
        else:
            return "cancel"

# Create the entire GUI program
program = PST_GUI()

program.window.mainloop()
