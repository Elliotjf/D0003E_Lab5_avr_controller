#ifndef BRIDGE_CONTROLLER_H
#define BRIDGE_CONTROLLER_H

#include "TinyTimber.h"
#include <stdint.h>

#define DIR_NONE   0
#define DIR_NORTH  1
#define DIR_SOUTH  2

#define SENSOR_N_ARRIVE  (1 << 0)
#define SENSOR_N_ENTER   (1 << 1)
#define SENSOR_S_ARRIVE  (1 << 2)
#define SENSOR_S_ENTER   (1 << 3)

#define LAMP_N_GREEN     (1 << 0)
#define LAMP_N_RED       (1 << 1)
#define LAMP_S_GREEN     (1 << 2)
#define LAMP_S_RED       (1 << 3)

typedef struct {
	Object super;

	int northQueue;
	int southQueue;
	int bridgeCount;

	int flowDir;
	int entryDir;
	int preferDir;

	int batchCount;
	int batchLimit;
} BridgeController;

void init_bridge(BridgeController *self, int arg);
int handle_sensor(BridgeController *self, int data);
int car_leave(BridgeController *self, int arg);

#endif