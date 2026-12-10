-- CV Breakout Box Controller
-- Copyright 2014 Blamsoft, Inc.
format_version = "1.0"

sample_rate_setup = {
	native = {
		22050,
		44100,
		48000,
		88200,
		96000,
		192000
	}
}

rt_input_setup = {
	notify = {
		"/environment/*",
		"/transport/play_pos",
		"/transport/tempo",
		"/transport/request_reset_audio",
		"/custom_properties/*",
        "/cv_inputs/cv_in_gate_1/*",
        "/cv_inputs/cv_in_gate_2/*",
        "/cv_inputs/cv_in_gate_3/*",
        "/cv_inputs/cv_in_gate_4/*",
        "/cv_inputs/cv_in_gate_5/*",
        "/cv_inputs/cv_in_gate_6/*",
        "/cv_inputs/cv_in_gate_7/*",
        "/cv_inputs/cv_in_gate_8/*",
        "/cv_inputs/cv_in_note_1/*",
        "/cv_inputs/cv_in_note_2/*",
        "/cv_inputs/cv_in_note_3/*",
        "/cv_inputs/cv_in_note_4/*",
        "/cv_inputs/cv_in_note_5/*",
        "/cv_inputs/cv_in_note_6/*",
        "/cv_inputs/cv_in_note_7/*",
        "/cv_inputs/cv_in_note_8/*",
        "/cv_inputs/cv_in_polygate/*",
        "/cv_inputs/cv_in_polynote/*",
        "/cv_outputs/cv_out_polygate/*",
        "/cv_outputs/cv_out_polynote/*",
        "/cv_outputs/cv_out_gate_1/*",
        "/cv_outputs/cv_out_gate_2/*",
        "/cv_outputs/cv_out_gate_3/*",
        "/cv_outputs/cv_out_gate_4/*",
        "/cv_outputs/cv_out_gate_5/*",
        "/cv_outputs/cv_out_gate_6/*",
        "/cv_outputs/cv_out_gate_7/*",
        "/cv_outputs/cv_out_gate_8/*",
        "/cv_outputs/cv_out_note_1/*",
        "/cv_outputs/cv_out_note_2/*",
        "/cv_outputs/cv_out_note_3/*",
        "/cv_outputs/cv_out_note_4/*",
        "/cv_outputs/cv_out_note_5/*",
        "/cv_outputs/cv_out_note_6/*",
        "/cv_outputs/cv_out_note_7/*",
        "/cv_outputs/cv_out_note_8/*",
	}
}

