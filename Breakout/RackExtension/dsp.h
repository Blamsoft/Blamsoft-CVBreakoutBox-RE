#define BATCH_SIZE 64

class dsp_t {
private:
	int cv_in_gate[8];
	int cv_in_note[8];
	int cv_in_gate_prev[8];
	int cv_in_note_prev[8];
	int cv_out_gate[8];
	int cv_out_note[8];
	bool cv_in_gate_1_connected_prev;
	bool cv_in_gate_2_connected_prev;
	bool cv_in_gate_3_connected_prev;
	bool cv_in_gate_4_connected_prev;
	bool cv_in_gate_5_connected_prev;
	bool cv_in_gate_6_connected_prev;
	bool cv_in_gate_7_connected_prev;
	bool cv_in_gate_8_connected_prev;
	class PolyCV_sender_t *polycv_sender;
	class PolyCV_receiver_t *polycv_receiver;
	// GUI Interface
	class data_t const *const properties;
	class outputs_t *const outputs;
public:
	// Public Interface
	dsp_t(data_t const *const properties_init, outputs_t *const outputs_init);
	void reset(void);
	void init(dsp_t const *const prev);
	void process(int batch_size);
	void transport(double play_position);
};
