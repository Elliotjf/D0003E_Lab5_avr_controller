#include "bridge_controller.h"
#include "serial.h"
#include "display.h"


/* ---------- INTERNAL ---------- */

static void update_display(BridgeController *self) {
	display_status(self->northQueue, self->southQueue, self->bridgeCount);
}

//Converts entryDir to the  four lamps (traffic lights)
//Ex: if north allowed to enter; north green, south red.
static uint8_t build_lamps(BridgeController *self) {
	uint8_t lamps = 0;

	if (self->entryDir == DIR_NORTH) {
		lamps |= LAMP_N_GREEN;
		lamps |= LAMP_S_RED;
		} else if (self->entryDir == DIR_SOUTH) {
		lamps |= LAMP_S_GREEN;
		lamps |= LAMP_N_RED;
		} else {
		lamps |= LAMP_N_RED;
		lamps |= LAMP_S_RED;
	}

	return lamps;
}


static void send_lamps(BridgeController *self) {
	serial_send(build_lamps(self));
}

//Runs when bridge empty, chooses next direction
//Only north waiting, next north. Same for south
//Both waiting, use preferDir and then flip this flag
static void choose_next_direction(BridgeController *self) {
	self->batchCount = 0;
	self->flowDir = DIR_NONE;

	if (self->northQueue > 0 && self->southQueue == 0) {
		self->entryDir = DIR_NORTH;
		self->preferDir = DIR_SOUTH;
	}
	else if (self->southQueue > 0 && self->northQueue == 0) {
		self->entryDir = DIR_SOUTH;
		self->preferDir = DIR_NORTH;
	}
	else if (self->northQueue > 0 && self->southQueue > 0) {
		self->entryDir = self->preferDir;
		self->preferDir = (self->preferDir == DIR_NORTH) ? DIR_SOUTH : DIR_NORTH;
	}
	else {
		self->entryDir = DIR_NONE;
	}
}

/* ---------- METHODS ---------- */

void init_bridge(BridgeController *self, int arg) {
	self->northQueue = 0;
	self->southQueue = 0;
	self->bridgeCount = 0;

	self->flowDir = DIR_NONE;
	self->entryDir = DIR_NONE;
	self->preferDir = DIR_NORTH;

	self->batchCount = 0;
	self->batchLimit = 3;

	send_lamps(self);
	update_display(self);
}

//Interprets the sensor bits and compares to the constants bellow
//
int handle_sensor(BridgeController *self, int data) {

	if (data & SENSOR_N_ARRIVE) {
		self->northQueue++;
	}

	if (data & SENSOR_S_ARRIVE) {
		self->southQueue++;
	}

	if (data & SENSOR_N_ENTER) {
		if (self->northQueue > 0) {
			self->northQueue--;
		}

		self->bridgeCount++;
		self->flowDir = DIR_NORTH;
		self->batchCount++;

		AFTER(SEC(5), self, car_leave, 0);

		if (self->southQueue > 0 && self->batchCount >= self->batchLimit) {
			self->entryDir = DIR_NONE;
			} else {
			self->entryDir = DIR_NORTH;
		}
	}

	if (data & SENSOR_S_ENTER) {
		if (self->southQueue > 0) {
			self->southQueue--;
		}

		self->bridgeCount++;
		self->flowDir = DIR_SOUTH;
		self->batchCount++;

		AFTER(SEC(5), self, car_leave, 0);

		if (self->northQueue > 0 && self->batchCount >= self->batchLimit) {
			self->entryDir = DIR_NONE;
			} else {
			self->entryDir = DIR_SOUTH;
		}
	}

	if (self->bridgeCount == 0) {
		choose_next_direction(self);
	}

	send_lamps(self);
	update_display(self);

	return 0;
}


int car_leave(BridgeController *self, int arg) {
	if (self->bridgeCount > 0) {
		self->bridgeCount--;
	}

	if (self->bridgeCount == 0) {
		choose_next_direction(self);
	}

	send_lamps(self);
	update_display(self);

	return 0;
}