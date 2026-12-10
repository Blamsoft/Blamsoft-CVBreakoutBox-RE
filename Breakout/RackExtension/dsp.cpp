#include "JukeboxTypes.h"
#include "debug.h"
#include "PolyCV.h"
#include "properties.h"
#include "outputs.h"
#include "dsp.h"

// --- Public ---
dsp_t::dsp_t(data_t const *const properties_init, outputs_t *const outputs_init) : 
	properties(properties_init), outputs(outputs_init) {
	polycv_sender = new PolyCV_sender_t;
	polycv_receiver = new PolyCV_receiver_t;
	for (int i = 0; i < 8; i++) {
		cv_in_gate[i] = 0;
		cv_in_note[i] = 0;
		cv_in_gate_prev[i] = 0;
		cv_in_note_prev[i] = 0;
		cv_out_gate[i] = 0;
		cv_out_note[i] = 0;
	}
	cv_in_gate_1_connected_prev = false;
	cv_in_gate_2_connected_prev = false;
	cv_in_gate_3_connected_prev = false;
	cv_in_gate_4_connected_prev = false;
	cv_in_gate_5_connected_prev = false;
	cv_in_gate_6_connected_prev = false;
	cv_in_gate_7_connected_prev = false;
	cv_in_gate_8_connected_prev = false;
}

void dsp_t::reset(void) {

}

void dsp_t::init(dsp_t const *const prev) {
	if (prev) {
	}
}

void dsp_t::transport(double play_position) {
	if (play_position) {
	}
}

void dsp_t::process(int batch_size) {
	if (batch_size) {
	}

	// gate in
	// disconnect
	if (!properties->cv_in_gate_1_connected && cv_in_gate_1_connected_prev) {
		if (cv_in_gate[0] != 0) {
			cv_in_gate[0] = cv_in_gate_prev[0] = 0;
			outputs->led_gate_in_1 = 0;
			polycv_sender->push_gate_event(0, (TJBox_UInt8)cv_in_gate[0]);
		}
	}
	if (!properties->cv_in_gate_2_connected && cv_in_gate_2_connected_prev) {
		if (cv_in_gate[1] != 0) {
			cv_in_gate[1] = cv_in_gate_prev[1] = 0;
			outputs->led_gate_in_2 = 0;
			polycv_sender->push_gate_event(1, (TJBox_UInt8)cv_in_gate[1]);
		}
	}
	if (!properties->cv_in_gate_3_connected && cv_in_gate_3_connected_prev) {
		if (cv_in_gate[2] != 0) {
			cv_in_gate[2] = cv_in_gate_prev[2] = 0;
			outputs->led_gate_in_3 = 0;
			polycv_sender->push_gate_event(2, (TJBox_UInt8)cv_in_gate[2]);
		}
	}
	if (!properties->cv_in_gate_4_connected && cv_in_gate_4_connected_prev) {
		if (cv_in_gate[3] != 0) {
			cv_in_gate[3] = cv_in_gate_prev[3] = 0;
			outputs->led_gate_in_4 = 0;
			polycv_sender->push_gate_event(3, (TJBox_UInt8)cv_in_gate[3]);
		}
	}
	if (!properties->cv_in_gate_5_connected && cv_in_gate_5_connected_prev) {
		if (cv_in_gate[4] != 0) {
			cv_in_gate[4] = cv_in_gate_prev[4] = 0;
			outputs->led_gate_in_5 = 0;
			polycv_sender->push_gate_event(4, (TJBox_UInt8)cv_in_gate[4]);
		}
	}
	if (!properties->cv_in_gate_6_connected && cv_in_gate_6_connected_prev) {
		if (cv_in_gate[5] != 0) {
			cv_in_gate[5] = cv_in_gate_prev[5] = 0;
			outputs->led_gate_in_6 = 0;
			polycv_sender->push_gate_event(5, (TJBox_UInt8)cv_in_gate[5]);
		}
	}
	if (!properties->cv_in_gate_7_connected && cv_in_gate_7_connected_prev) {
		if (cv_in_gate[6] != 0) {
			cv_in_gate[6] = cv_in_gate_prev[6] = 0;
			outputs->led_gate_in_7 = 0;
			polycv_sender->push_gate_event(6, (TJBox_UInt8)cv_in_gate[6]);
		}
	}
	if (!properties->cv_in_gate_8_connected && cv_in_gate_8_connected_prev) {
		if (cv_in_gate[7] != 0) {
			cv_in_gate[7] = cv_in_gate_prev[7] = 0;
			outputs->led_gate_in_8 = 0;
			polycv_sender->push_gate_event(7, (TJBox_UInt8)cv_in_gate[7]);
		}
	}
	cv_in_gate_1_connected_prev = properties->cv_in_gate_1_connected; 
	cv_in_gate_2_connected_prev = properties->cv_in_gate_2_connected; 
	cv_in_gate_3_connected_prev = properties->cv_in_gate_3_connected; 
	cv_in_gate_4_connected_prev = properties->cv_in_gate_4_connected; 
	cv_in_gate_5_connected_prev = properties->cv_in_gate_5_connected; 
	cv_in_gate_6_connected_prev = properties->cv_in_gate_6_connected; 
	cv_in_gate_7_connected_prev = properties->cv_in_gate_7_connected; 
	cv_in_gate_8_connected_prev = properties->cv_in_gate_8_connected;

	// connected
	// input 1
	if (properties->cv_in_gate_1_connected && properties->cv_in_gate_1_value >= 0) {
		outputs->led_gate_in_1 = (int)(properties->cv_in_gate_1_value*10 + 0.5);
		cv_in_gate[0] = (int)(properties->cv_in_gate_1_value*127 + 0.5);
	}
	if (properties->cv_in_note_1_connected && properties->cv_in_note_1_value >= 0) {
		cv_in_note[0] = (int)(properties->cv_in_note_1_value*127 + 0.5);
	}		
	if (cv_in_note[0] != cv_in_note_prev[0]) {
		if (cv_in_gate_prev[0] > 0) {
			polycv_sender->push_event(0, (TJBox_UInt8)cv_in_note_prev[0], 0);
		}
		polycv_sender->push_event(0, (TJBox_UInt8)cv_in_note[0], (TJBox_UInt8)cv_in_gate[0]);
	}
	else if (cv_in_gate[0] != cv_in_gate_prev[0]) {
		polycv_sender->push_gate_event(0, (TJBox_UInt8)cv_in_gate[0]);
	}
	cv_in_note_prev[0] = cv_in_note[0];
	cv_in_gate_prev[0] = cv_in_gate[0];

	// input 2
	if (properties->cv_in_gate_2_connected && properties->cv_in_gate_2_value >= 0) {
		outputs->led_gate_in_2 = (int)(properties->cv_in_gate_2_value*10 + 0.5);
		cv_in_gate[1] = (int)(properties->cv_in_gate_2_value*127 + 0.5);
	}
	if (properties->cv_in_note_2_connected && properties->cv_in_note_2_value >= 0) {
		cv_in_note[1] = (int)(properties->cv_in_note_2_value*127 + 0.5);
	}		
	if (cv_in_note[1] != cv_in_note_prev[1]) {
		if (cv_in_gate_prev[1] > 0) {
			polycv_sender->push_event(1, (TJBox_UInt8)cv_in_note_prev[1], 0);
		}
		polycv_sender->push_event(1, (TJBox_UInt8)cv_in_note[1], (TJBox_UInt8)cv_in_gate[1]);
	}
	else if (cv_in_gate[1] != cv_in_gate_prev[1]) {
		polycv_sender->push_gate_event(1, (TJBox_UInt8)cv_in_gate[1]);
	}
	cv_in_note_prev[1] = cv_in_note[1];
	cv_in_gate_prev[1] = cv_in_gate[1];

	// input 3
	if (properties->cv_in_gate_3_connected && properties->cv_in_gate_3_value >= 0) {
		outputs->led_gate_in_3 = (int)(properties->cv_in_gate_3_value*10 + 0.5);
		cv_in_gate[2] = (int)(properties->cv_in_gate_3_value*127 + 0.5);
	}
	if (properties->cv_in_note_3_connected && properties->cv_in_note_3_value >= 0) {
		cv_in_note[2] = (int)(properties->cv_in_note_3_value*127 + 0.5);
	}		
	if (cv_in_note[2] != cv_in_note_prev[2]) {
		if (cv_in_gate_prev[2] > 0) {
			polycv_sender->push_event(2, (TJBox_UInt8)cv_in_note_prev[2], 0);
		}
		polycv_sender->push_event(2, (TJBox_UInt8)cv_in_note[2], (TJBox_UInt8)cv_in_gate[2]);
	}
	else if (cv_in_gate[2] != cv_in_gate_prev[2]) {
		polycv_sender->push_gate_event(2, (TJBox_UInt8)cv_in_gate[2]);
	}
	cv_in_note_prev[2] = cv_in_note[2];
	cv_in_gate_prev[2] = cv_in_gate[2];

	// input 4 
	if (properties->cv_in_gate_4_connected && properties->cv_in_gate_4_value >= 0) {
		outputs->led_gate_in_4 = (int)(properties->cv_in_gate_4_value*10 + 0.5);
		cv_in_gate[3] = (int)(properties->cv_in_gate_4_value*127 + 0.5);
	}
	if (properties->cv_in_note_4_connected && properties->cv_in_note_4_value >= 0) {
		cv_in_note[3] = (int)(properties->cv_in_note_4_value*127 + 0.5);
	}		
	if (cv_in_note[3] != cv_in_note_prev[3]) {
		if (cv_in_gate_prev[3] > 0) {
			polycv_sender->push_event(3, (TJBox_UInt8)cv_in_note_prev[3], 0);
		}
		polycv_sender->push_event(3, (TJBox_UInt8)cv_in_note[3], (TJBox_UInt8)cv_in_gate[3]);
	}
	else if (cv_in_gate[3] != cv_in_gate_prev[3]) {
		polycv_sender->push_gate_event(3, (TJBox_UInt8)cv_in_gate[3]);
	}
	cv_in_note_prev[3] = cv_in_note[3];
	cv_in_gate_prev[3] = cv_in_gate[3];

	// input 5
	if (properties->cv_in_gate_5_connected && properties->cv_in_gate_5_value >= 0) {
		outputs->led_gate_in_5 = (int)(properties->cv_in_gate_5_value*10 + 0.5);
		cv_in_gate[4] = (int)(properties->cv_in_gate_5_value*127 + 0.5);
	}
	if (properties->cv_in_note_5_connected && properties->cv_in_note_5_value >= 0) {
		cv_in_note[4] = (int)(properties->cv_in_note_5_value*127 + 0.5);
	}		
	if (cv_in_note[4] != cv_in_note_prev[4]) {
		if (cv_in_gate_prev[4] > 0) {
			polycv_sender->push_event(4, (TJBox_UInt8)cv_in_note_prev[4], 0);
		}
		polycv_sender->push_event(4, (TJBox_UInt8)cv_in_note[4], (TJBox_UInt8)cv_in_gate[4]);
	}
	else if (cv_in_gate[4] != cv_in_gate_prev[4]) {
		polycv_sender->push_gate_event(4, (TJBox_UInt8)cv_in_gate[4]);
	}
	cv_in_note_prev[4] = cv_in_note[4];
	cv_in_gate_prev[4] = cv_in_gate[4];

	// input 6
	if (properties->cv_in_gate_6_connected && properties->cv_in_gate_6_value >= 0) {
		outputs->led_gate_in_6 = (int)(properties->cv_in_gate_6_value*10 + 0.5);
		cv_in_gate[5] = (int)(properties->cv_in_gate_6_value*127 + 0.5);
	}
	if (properties->cv_in_note_6_connected && properties->cv_in_note_6_value >= 0) {
		cv_in_note[5] = (int)(properties->cv_in_note_6_value*127 + 0.5);
	}		
	if (cv_in_note[5] != cv_in_note_prev[5]) {
		if (cv_in_gate_prev[5] > 0) {
			polycv_sender->push_event(5, (TJBox_UInt8)cv_in_note_prev[5], 0);
		}
		polycv_sender->push_event(5, (TJBox_UInt8)cv_in_note[5], (TJBox_UInt8)cv_in_gate[5]);
	}
	else if (cv_in_gate[5] != cv_in_gate_prev[5]) {
		polycv_sender->push_gate_event(5, (TJBox_UInt8)cv_in_gate[5]);
	}
	cv_in_note_prev[5] = cv_in_note[5];
	cv_in_gate_prev[5] = cv_in_gate[5];

	// input 7
	if (properties->cv_in_gate_7_connected && properties->cv_in_gate_7_value >= 0) {
		outputs->led_gate_in_7 = (int)(properties->cv_in_gate_7_value*10 + 0.5);
		cv_in_gate[6] = (int)(properties->cv_in_gate_7_value*127 + 0.5);
	}
	if (properties->cv_in_note_7_connected && properties->cv_in_note_7_value >= 0) {
		cv_in_note[6] = (int)(properties->cv_in_note_7_value*127 + 0.5);
	}		
	if (cv_in_note[6] != cv_in_note_prev[6]) {
		if (cv_in_gate_prev[6] > 0) {
			polycv_sender->push_event(6, (TJBox_UInt8)cv_in_note_prev[6], 0);
		}
		polycv_sender->push_event(6, (TJBox_UInt8)cv_in_note[6], (TJBox_UInt8)cv_in_gate[6]);
	}
	else if (cv_in_gate[6] != cv_in_gate_prev[6]) {
		polycv_sender->push_gate_event(6, (TJBox_UInt8)cv_in_gate[6]);
	}
	cv_in_note_prev[6] = cv_in_note[6];
	cv_in_gate_prev[6] = cv_in_gate[6];

	// input 8
	if (properties->cv_in_gate_8_connected && properties->cv_in_gate_8_value >= 0) {
		outputs->led_gate_in_8 = (int)(properties->cv_in_gate_8_value*10 + 0.5);
		cv_in_gate[7] = (int)(properties->cv_in_gate_8_value*127 + 0.5);
	}
	if (properties->cv_in_note_8_connected && properties->cv_in_note_8_value >= 0) {
		cv_in_note[7] = (int)(properties->cv_in_note_8_value*127 + 0.5);
	}		
	if (cv_in_note[7] != cv_in_note_prev[7]) {
		if (cv_in_gate_prev[7] > 0) {
			polycv_sender->push_event(7, (TJBox_UInt8)cv_in_note_prev[7], 0);
		}
		polycv_sender->push_event(7, (TJBox_UInt8)cv_in_note[7], (TJBox_UInt8)cv_in_gate[7]);
	}
	else if (cv_in_gate[7] != cv_in_gate_prev[7]) {
		polycv_sender->push_gate_event(7, (TJBox_UInt8)cv_in_gate[7]);
	}
	cv_in_note_prev[7] = cv_in_note[7];
	cv_in_gate_prev[7] = cv_in_gate[7];

	outputs->cv_out_polygate = polycv_sender->pop_polygate_value();
	outputs->cv_out_polynote = polycv_sender->pop_polynote_value();

	// polygate in, polynote in
	bool polygate_valid = false;
	if (properties->cv_in_polygate_connected && properties->cv_in_polygate_value < 0) {
		if (polycv_receiver->gate_handshake((TJBox_Float32)properties->cv_in_polygate_value) == 1) {
			polygate_valid = true;
		}
	}
	else {
		polycv_receiver->reset_gate_handshake();
	}
	bool polynote_valid = false;
	if (properties->cv_in_polynote_connected && properties->cv_in_polynote_value < 0) {
		if (polycv_receiver->note_handshake((TJBox_Float32)properties->cv_in_polynote_value) == 1) {
			polynote_valid = true;
		}
	}
	else {
		polycv_receiver->reset_note_handshake();
	}
	if (polygate_valid && polynote_valid) {
		// PolyCV
		PolyCV_event_t my_event;
		polycv_receiver->receive_values((TJBox_Float32)properties->cv_in_polynote_value, (TJBox_Float32)properties->cv_in_polygate_value);
		while (polycv_receiver->pop_event(&my_event)) {
			WriteDebug("receive event: %d, %d, %d\n", my_event.channel, my_event.note, my_event.gate);
			if (my_event.channel < 8) {
				cv_out_note[my_event.channel] = my_event.note;
				cv_out_gate[my_event.channel] = my_event.gate;
			}
		}
	}
	else if (polynote_valid) {
		// PolyCV
		PolyCV_event_t my_event;
		polycv_receiver->receive_note_value((TJBox_Float32)properties->cv_in_polynote_value);
		while (polycv_receiver->pop_event(&my_event)) {
			WriteDebug("receive event: %d, %d, %d\n", my_event.channel, my_event.note, my_event.gate);
			if (my_event.channel < 8) {
				cv_out_note[my_event.channel] = my_event.note;
			}
		}
	}
	else if (polygate_valid) {
		// PolyCV
		PolyCV_event_t my_event;
		polycv_receiver->receive_gate_value((TJBox_Float32)properties->cv_in_polygate_value);
		while (polycv_receiver->pop_event(&my_event)) {
			WriteDebug("receive event: %d, %d, %d\n", my_event.channel, my_event.note, my_event.gate);
			if (my_event.channel < 8) {
				cv_out_gate[my_event.channel] = my_event.gate;
			}
		}
	}
	if (!polygate_valid) {
		for (int i = 0; i < 8; i++) {
			cv_out_gate[i] = 0;
		}
	}
	// gate out
	if (properties->cv_out_gate_1_connected) {
		outputs->cv_out_gate_1 = cv_out_gate[0]/127.0;
	}
	if (properties->cv_out_gate_2_connected) {
		outputs->cv_out_gate_2 = cv_out_gate[1]/127.0;
	}
	if (properties->cv_out_gate_3_connected) {
		outputs->cv_out_gate_3 = cv_out_gate[2]/127.0;
	}
	if (properties->cv_out_gate_4_connected) {
		outputs->cv_out_gate_4 = cv_out_gate[3]/127.0;
	}
	if (properties->cv_out_gate_5_connected) {
		outputs->cv_out_gate_5 = cv_out_gate[4]/127.0;
	}
	if (properties->cv_out_gate_6_connected) {
		outputs->cv_out_gate_6 = cv_out_gate[5]/127.0;
	}
	if (properties->cv_out_gate_7_connected) {
		outputs->cv_out_gate_7 = cv_out_gate[6]/127.0;
	}
	if (properties->cv_out_gate_8_connected) {
		outputs->cv_out_gate_8 = cv_out_gate[7]/127.0;
	}
	// note out
	if (properties->cv_out_note_1_connected) {
		outputs->cv_out_note_1 = cv_out_note[0]/127.0;
	}
	if (properties->cv_out_note_2_connected) {
		outputs->cv_out_note_2 = cv_out_note[1]/127.0;
	}
	if (properties->cv_out_note_3_connected) {
		outputs->cv_out_note_3 = cv_out_note[2]/127.0;
	}
	if (properties->cv_out_note_4_connected) {
		outputs->cv_out_note_4 = cv_out_note[3]/127.0;
	}
	if (properties->cv_out_note_5_connected) {
		outputs->cv_out_note_5 = cv_out_note[4]/127.0;
	}
	if (properties->cv_out_note_6_connected) {
		outputs->cv_out_note_6 = cv_out_note[5]/127.0;
	}
	if (properties->cv_out_note_7_connected) {
		outputs->cv_out_note_7 = cv_out_note[6]/127.0;
	}
	if (properties->cv_out_note_8_connected) {
		outputs->cv_out_note_8 = cv_out_note[7]/127.0;
	}
	// leds
	if (properties->cv_out_gate_1_connected) {
		outputs->led_gate_out_1 = (int)(outputs->cv_out_gate_1*10 + 0.5);
	}
	else {
		outputs->led_gate_out_1 = 0;
	}
	if (properties->cv_out_gate_2_connected) {
		outputs->led_gate_out_2 = (int)(outputs->cv_out_gate_2*10 + 0.5);
	}
	else {
		outputs->led_gate_out_2 = 0;
	}
	if (properties->cv_out_gate_3_connected) {
		outputs->led_gate_out_3 = (int)(outputs->cv_out_gate_3*10 + 0.5);
	}
	else {
		outputs->led_gate_out_3 = 0;
	}
	if (properties->cv_out_gate_4_connected) {
		outputs->led_gate_out_4 = (int)(outputs->cv_out_gate_4*10 + 0.5);
	}
	else {
		outputs->led_gate_out_4 = 0;
	}
	if (properties->cv_out_gate_5_connected) {
		outputs->led_gate_out_5 = (int)(outputs->cv_out_gate_5*10 + 0.5);
	}
	else {
		outputs->led_gate_out_5 = 0;
	}
	if (properties->cv_out_gate_6_connected) {
		outputs->led_gate_out_6 = (int)(outputs->cv_out_gate_6*10 + 0.5);
	}
	else {
		outputs->led_gate_out_6 = 0;
	}
	if (properties->cv_out_gate_7_connected) {
		outputs->led_gate_out_7 = (int)(outputs->cv_out_gate_7*10 + 0.5);
	}
	else {
		outputs->led_gate_out_7 = 0;
	}
	if (properties->cv_out_gate_8_connected) {
		outputs->led_gate_out_8 = (int)(outputs->cv_out_gate_8*10 + 0.5);
	}
	else {
		outputs->led_gate_out_8 = 0;
	}
}
