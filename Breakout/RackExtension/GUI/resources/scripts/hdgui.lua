-- Merger GUI Script
-- Copyright 2014 Blamsoft, Inc.
format_version = "1.0"

front = jbox.panel{
	graphics= { main_node="/root/Panel" },
	widgets = {
		-- Device Name
		jbox.device_name{
			graphics={
				main_node="/root/gui/Device_Name",
			},
		},
		-- Gate In LEDs
		jbox.sequence_meter{
			graphics={
				main_node="/root/gui/Main_Panel/LEDs_Gate_In/LED_1",
			},
			value="/custom_properties/led_gate_in_1",
			-- ui_name = "LED Gate Input 1"
			-- min = 0
			-- max = 10
			-- stepped = true
			-- rt_owner = true
		},
		jbox.sequence_meter{
			graphics={
				main_node="/root/gui/Main_Panel/LEDs_Gate_In/LED_2",
			},
			value="/custom_properties/led_gate_in_2",
			-- ui_name = "LED Gate Input 2"
			-- min = 0
			-- max = 10
			-- stepped = true
			-- rt_owner = true
		},
		jbox.sequence_meter{
			graphics={
				main_node="/root/gui/Main_Panel/LEDs_Gate_In/LED_3",
			},
			value="/custom_properties/led_gate_in_3",
			-- ui_name = "LED Gate Input 3"
			-- min = 0
			-- max = 10
			-- stepped = true
			-- rt_owner = true
		},
		jbox.sequence_meter{
			graphics={
				main_node="/root/gui/Main_Panel/LEDs_Gate_In/LED_4",
			},
			value="/custom_properties/led_gate_in_4",
			-- ui_name = "LED Gate Input 4"
			-- min = 0
			-- max = 10
			-- stepped = true
			-- rt_owner = true
		},
		jbox.sequence_meter{
			graphics={
				main_node="/root/gui/Main_Panel/LEDs_Gate_In/LED_5",
			},
			value="/custom_properties/led_gate_in_5",
			-- ui_name = "LED Gate Input 5"
			-- min = 0
			-- max = 10
			-- stepped = true
			-- rt_owner = true
		},
		jbox.sequence_meter{
			graphics={
				main_node="/root/gui/Main_Panel/LEDs_Gate_In/LED_6",
			},
			value="/custom_properties/led_gate_in_6",
			-- ui_name = "LED Gate Input 6"
			-- min = 0
			-- max = 10
			-- stepped = true
			-- rt_owner = true
		},
		jbox.sequence_meter{
			graphics={
				main_node="/root/gui/Main_Panel/LEDs_Gate_In/LED_7",
			},
			value="/custom_properties/led_gate_in_7",
			-- ui_name = "LED Gate Input 7"
			-- min = 0
			-- max = 10
			-- stepped = true
			-- rt_owner = true
		},
		jbox.sequence_meter{
			graphics={
				main_node="/root/gui/Main_Panel/LEDs_Gate_In/LED_8",
			},
			value="/custom_properties/led_gate_in_8",
			-- ui_name = "LED Gate Input 8"
			-- min = 0
			-- max = 10
			-- stepped = true
			-- rt_owner = true
		},
		-- Gate Out LEDs
		jbox.sequence_meter{
			graphics={
				main_node="/root/gui/Main_Panel/LEDs_Gate_Out/LED_1",
			},
			value="/custom_properties/led_gate_out_1",
			-- ui_name = "LED Gate Output 1"
			-- min = 0
			-- max = 10
			-- stepped = true
			-- rt_owner = true
		},
		jbox.sequence_meter{
			graphics={
				main_node="/root/gui/Main_Panel/LEDs_Gate_Out/LED_2",
			},
			value="/custom_properties/led_gate_out_2",
			-- ui_name = "LED Gate Output 2"
			-- min = 0
			-- max = 10
			-- stepped = true
			-- rt_owner = true
		},
		jbox.sequence_meter{
			graphics={
				main_node="/root/gui/Main_Panel/LEDs_Gate_Out/LED_3",
			},
			value="/custom_properties/led_gate_out_3",
			-- ui_name = "LED Gate Output 3"
			-- min = 0
			-- max = 10
			-- stepped = true
			-- rt_owner = true
		},
		jbox.sequence_meter{
			graphics={
				main_node="/root/gui/Main_Panel/LEDs_Gate_Out/LED_4",
			},
			value="/custom_properties/led_gate_out_4",
			-- ui_name = "LED Gate Output 4"
			-- min = 0
			-- max = 10
			-- stepped = true
			-- rt_owner = true
		},
		jbox.sequence_meter{
			graphics={
				main_node="/root/gui/Main_Panel/LEDs_Gate_Out/LED_5",
			},
			value="/custom_properties/led_gate_out_5",
			-- ui_name = "LED Gate Output 5"
			-- min = 0
			-- max = 10
			-- stepped = true
			-- rt_owner = true
		},
		jbox.sequence_meter{
			graphics={
				main_node="/root/gui/Main_Panel/LEDs_Gate_Out/LED_6",
			},
			value="/custom_properties/led_gate_out_6",
			-- ui_name = "LED Gate Output 6"
			-- min = 0
			-- max = 10
			-- stepped = true
			-- rt_owner = true
		},
		jbox.sequence_meter{
			graphics={
				main_node="/root/gui/Main_Panel/LEDs_Gate_Out/LED_7",
			},
			value="/custom_properties/led_gate_out_7",
			-- ui_name = "LED Gate Output 7"
			-- min = 0
			-- max = 10
			-- stepped = true
			-- rt_owner = true
		},
		jbox.sequence_meter{
			graphics={
				main_node="/root/gui/Main_Panel/LEDs_Gate_Out/LED_8",
			},
			value="/custom_properties/led_gate_out_8",
			-- ui_name = "LED Gate Output 8"
			-- min = 0
			-- max = 10
			-- stepped = true
			-- rt_owner = true
		},
	},
}

back = jbox.panel{
	graphics={ main_node="/root/Panel" },
	widgets = {
		-- Device Name
		jbox.device_name{
			graphics={
				main_node="/root/Device_Name",
			},
		},
		-- Connections
		-- Polygate Out
		jbox.cv_input_socket{
			graphics={
				main_node="/root/Sockets/CV_Sockets_Gate_In/CV_In_1",
			},
			socket = "/cv_inputs/cv_in_gate_1",
			-- ui_name = "CV Input Gate 1"
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/Sockets/CV_Sockets_Gate_In/CV_In_2",
			},
			socket = "/cv_inputs/cv_in_gate_2",
			-- ui_name = "CV Input Gate 2"
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/Sockets/CV_Sockets_Gate_In/CV_In_3",
			},
			socket = "/cv_inputs/cv_in_gate_3",
			-- ui_name = "CV Input Gate 3"
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/Sockets/CV_Sockets_Gate_In/CV_In_4",
			},
			socket = "/cv_inputs/cv_in_gate_4",
			-- ui_name = "CV Input Gate 4"
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/Sockets/CV_Sockets_Gate_In/CV_In_5",
			},
			socket = "/cv_inputs/cv_in_gate_5",
			-- ui_name = "CV Input Gate 5"
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/Sockets/CV_Sockets_Gate_In/CV_In_6",
			},
			socket = "/cv_inputs/cv_in_gate_6",
			-- ui_name = "CV Input Gate 6"
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/Sockets/CV_Sockets_Gate_In/CV_In_7",
			},
			socket = "/cv_inputs/cv_in_gate_7",
			-- ui_name = "CV Input Gate 7"
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/Sockets/CV_Sockets_Gate_In/CV_In_8",
			},
			socket = "/cv_inputs/cv_in_gate_8",
			-- ui_name = "CV Input Gate 8"
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/Sockets/CV_Sockets_Gate_In/CV_Out",
			},
			socket = "/cv_outputs/cv_out_polygate",
			-- ui_name = "CV Output Polygate"
		},
		-- Polynote Out
		jbox.cv_input_socket{
			graphics={
				main_node="/root/Sockets/CV_Sockets_Note_In/CV_In_1",
			},
			socket = "/cv_inputs/cv_in_note_1",
			-- ui_name = "CV Input Note 1"
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/Sockets/CV_Sockets_Note_In/CV_In_2",
			},
			socket = "/cv_inputs/cv_in_note_2",
			-- ui_name = "CV Input Note 2"
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/Sockets/CV_Sockets_Note_In/CV_In_3",
			},
			socket = "/cv_inputs/cv_in_note_3",
			-- ui_name = "CV Input Note 3"
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/Sockets/CV_Sockets_Note_In/CV_In_4",
			},
			socket = "/cv_inputs/cv_in_note_4",
			-- ui_name = "CV Input Note 4"
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/Sockets/CV_Sockets_Note_In/CV_In_5",
			},
			socket = "/cv_inputs/cv_in_note_5",
			-- ui_name = "CV Input Note 5"
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/Sockets/CV_Sockets_Note_In/CV_In_6",
			},
			socket = "/cv_inputs/cv_in_note_6",
			-- ui_name = "CV Input Note 6"
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/Sockets/CV_Sockets_Note_In/CV_In_7",
			},
			socket = "/cv_inputs/cv_in_note_7",
			-- ui_name = "CV Input Note 7"
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/Sockets/CV_Sockets_Note_In/CV_In_8",
			},
			socket = "/cv_inputs/cv_in_note_8",
			-- ui_name = "CV Input Note 8"
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/Sockets/CV_Sockets_Note_In/CV_Out",
			},
			socket = "/cv_outputs/cv_out_polynote",
			-- ui_name = "CV Output Polynote"
		},
		-- Polygate In
		jbox.cv_input_socket{
			graphics={
				main_node="/root/Sockets/CV_Sockets_Gate_Out/CV_In",
			},
			socket = "/cv_inputs/cv_in_polygate",
			-- ui_name = "CV Input Polygate"
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/Sockets/CV_Sockets_Gate_Out/CV_Out_1",
			},
			socket = "/cv_outputs/cv_out_gate_1",
			-- ui_name = "CV Output Gate 1"
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/Sockets/CV_Sockets_Gate_Out/CV_Out_2",
			},
			socket = "/cv_outputs/cv_out_gate_2",
			-- ui_name = "CV Output Gate 2"
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/Sockets/CV_Sockets_Gate_Out/CV_Out_3",
			},
			socket = "/cv_outputs/cv_out_gate_3",
			-- ui_name = "CV Output Gate 3"
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/Sockets/CV_Sockets_Gate_Out/CV_Out_4",
			},
			socket = "/cv_outputs/cv_out_gate_4",
			-- ui_name = "CV Output Gate 4"
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/Sockets/CV_Sockets_Gate_Out/CV_Out_5",
			},
			socket = "/cv_outputs/cv_out_gate_5",
			-- ui_name = "CV Output Gate 5"
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/Sockets/CV_Sockets_Gate_Out/CV_Out_6",
			},
			socket = "/cv_outputs/cv_out_gate_6",
			-- ui_name = "CV Output Gate 6"
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/Sockets/CV_Sockets_Gate_Out/CV_Out_7",
			},
			socket = "/cv_outputs/cv_out_gate_7",
			-- ui_name = "CV Output Gate 7"
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/Sockets/CV_Sockets_Gate_Out/CV_Out_8",
			},
			socket = "/cv_outputs/cv_out_gate_8",
			-- ui_name = "CV Output Gate 8"
		},
		-- Polynote In
		jbox.cv_input_socket{
			graphics={
				main_node="/root/Sockets/CV_Sockets_Note_Out/CV_In",
			},
			socket = "/cv_inputs/cv_in_polynote",
			-- ui_name = "CV Input Polynote"
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/Sockets/CV_Sockets_Note_Out/CV_Out_1",
			},
			socket = "/cv_outputs/cv_out_note_1",
			-- ui_name = "CV Output Note 1"
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/Sockets/CV_Sockets_Note_Out/CV_Out_2",
			},
			socket = "/cv_outputs/cv_out_note_2",
			-- ui_name = "CV Output Note 2"
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/Sockets/CV_Sockets_Note_Out/CV_Out_3",
			},
			socket = "/cv_outputs/cv_out_note_3",
			-- ui_name = "CV Output Note 3"
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/Sockets/CV_Sockets_Note_Out/CV_Out_4",
			},
			socket = "/cv_outputs/cv_out_note_4",
			-- ui_name = "CV Output Note 4"
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/Sockets/CV_Sockets_Note_Out/CV_Out_5",
			},
			socket = "/cv_outputs/cv_out_note_5",
			-- ui_name = "CV Output Note 5"
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/Sockets/CV_Sockets_Note_Out/CV_Out_6",
			},
			socket = "/cv_outputs/cv_out_note_6",
			-- ui_name = "CV Output Note 6"
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/Sockets/CV_Sockets_Note_Out/CV_Out_7",
			},
			socket = "/cv_outputs/cv_out_note_7",
			-- ui_name = "CV Output Note 7"
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/Sockets/CV_Sockets_Note_Out/CV_Out_8",
			},
			socket = "/cv_outputs/cv_out_note_8",
			-- ui_name = "CV Output Note 8"
		},
		-- Placeholder
		jbox.placeholder{
			graphics={
				main_node="/root/Placeholder",
			},
		},
	}
}

folded_front = jbox.panel{
	graphics={ main_node="/root/Panel" },
	widgets = {
		-- Device Name
		jbox.device_name{
			graphics={
				main_node="/root/Device_Name",
			},
		},
	}
}

folded_back = jbox.panel{
	graphics={ main_node="/root/Panel" },
	widgets = {
		-- Device Name
		jbox.device_name{
			graphics={
				main_node="/root/Device_Name",
			},
		},
	},
	cable_origin = { main_node="/root/Cable_Origin" }
}


































































