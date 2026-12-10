-- CV Breakout Box Properties Script
-- Copyright 2013 Blamsoft, Inc.
format_version = "1.0"

custom_properties = jbox.property_set{
    document_owner = {
        properties = {
        },
    },
    rtc_owner = {
        properties = {
            instance = jbox.native_object{
                property_tag = 200,
                default = {"Instance", {}}
            },
        }
    },
    rt_owner = {
        properties = {
            led_gate_in_1 = jbox.number{
                property_tag = 201,
                default = 0,
                ui_name = jbox.ui_text("LED Gate Input 1"),
                steps = 11,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            led_gate_in_2 = jbox.number{
                property_tag = 202,
                default = 0,
                ui_name = jbox.ui_text("LED Gate Input 2"),
                steps = 11,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            led_gate_in_3 = jbox.number{
                property_tag = 203,
                default = 0,
                ui_name = jbox.ui_text("LED Gate Input 3"),
                steps = 11,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            led_gate_in_4 = jbox.number{
                property_tag = 204,
                default = 0,
                ui_name = jbox.ui_text("LED Gate Input 4"),
                steps = 11,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            led_gate_in_5 = jbox.number{
                property_tag = 205,
                default = 0,
                ui_name = jbox.ui_text("LED Gate Input 5"),
                steps = 11,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            led_gate_in_6 = jbox.number{
                property_tag = 206,
                default = 0,
                ui_name = jbox.ui_text("LED Gate Input 6"),
                steps = 11,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            led_gate_in_7 = jbox.number{
                property_tag = 207,
                default = 0,
                ui_name = jbox.ui_text("LED Gate Input 7"),
                steps = 11,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            led_gate_in_8 = jbox.number{
                property_tag = 208,
                default = 0,
                ui_name = jbox.ui_text("LED Gate Input 8"),
                steps = 11,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            led_gate_out_1 = jbox.number{
                property_tag = 209,
                default = 0,
                ui_name = jbox.ui_text("LED Gate Output 1"),
                steps = 11,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            led_gate_out_2 = jbox.number{
                property_tag = 210,
                default = 0,
                ui_name = jbox.ui_text("LED Gate Output 2"),
                steps = 11,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            led_gate_out_3 = jbox.number{
                property_tag = 211,
                default = 0,
                ui_name = jbox.ui_text("LED Gate Output 3"),
                steps = 11,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            led_gate_out_4 = jbox.number{
                property_tag = 212,
                default = 0,
                ui_name = jbox.ui_text("LED Gate Output 4"),
                steps = 11,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            led_gate_out_5 = jbox.number{
                property_tag = 213,
                default = 0,
                ui_name = jbox.ui_text("LED Gate Output 5"),
                steps = 11,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            led_gate_out_6 = jbox.number{
                property_tag = 214,
                default = 0,
                ui_name = jbox.ui_text("LED Gate Output 6"),
                steps = 11,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            led_gate_out_7 = jbox.number{
                property_tag = 215,
                default = 0,
                ui_name = jbox.ui_text("LED Gate Output 7"),
                steps = 11,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            led_gate_out_8 = jbox.number{
                property_tag = 216,
                default = 0,
                ui_name = jbox.ui_text("LED Gate Output 8"),
                steps = 11,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 10,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
        }
    }
}

midi_implementation_chart = {
    midi_cc_chart = {
    }
}

remote_implementation_chart = {
}

ui_groups = {
}

audio_inputs = {
}

audio_outputs = {
}

cv_inputs = {
    cv_in_gate_1 = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Gate 1")
    },
    cv_in_gate_2 = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Gate 2")
    },
    cv_in_gate_3 = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Gate 3")
    },
    cv_in_gate_4 = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Gate 4")
    },
    cv_in_gate_5 = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Gate 5")
    },
    cv_in_gate_6 = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Gate 6")
    },
    cv_in_gate_7 = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Gate 7")
    },
    cv_in_gate_8 = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Gate 8")
    },
    cv_in_note_1 = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Note 1")
    },
    cv_in_note_2 = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Note 2")
    },
    cv_in_note_3 = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Note 3")
    },
    cv_in_note_4 = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Note 4")
    },
    cv_in_note_5 = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Note 5")
    },
    cv_in_note_6 = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Note 6")
    },
    cv_in_note_7 = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Note 7")
    },
    cv_in_note_8 = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Note 8")
    },
    cv_in_polygate = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Polygate")
    },
    cv_in_polynote = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Polynote")
    },
}

cv_outputs = {
    cv_out_polygate = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Polygate")
    },
    cv_out_polynote = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Polynote")
    },
    cv_out_gate_1 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Gate 1")
    },
    cv_out_gate_2 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Gate 2")
    },
    cv_out_gate_3 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Gate 3")
    },
    cv_out_gate_4 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Gate 4")
    },
    cv_out_gate_5 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Gate 5")
    },
    cv_out_gate_6 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Gate 6")
    },
    cv_out_gate_7 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Gate 7")
    },
    cv_out_gate_8 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Gate 8")
    },
    cv_out_note_1 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Note 1")
    },
    cv_out_note_2 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Note 2")
    },
    cv_out_note_3 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Note 3")
    },
    cv_out_note_4 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Note 4")
    },
    cv_out_note_5 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Note 5")
    },
    cv_out_note_6 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Note 6")
    },
    cv_out_note_7 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Note 7")
    },
    cv_out_note_8 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Note 8")
    },
}


