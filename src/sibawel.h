/*******************************************************************************
 * (file description)
 * 
 * Copyright 2021 Samuel Matthew Koesnadi
 * 
 * File path: sibawel.h
 * Project name: walet-mocksibawel
 * 
 * This code is intended for commercial use. All rights reserved to the owner listed here. 
 * Redistribution and modification from third party are prohibited.
 ******************************************************************************/
/*
 * common_definitions.h
 *
 *  Created on: Nov 29, 2020
 *      Author: radoxpi
 */

#ifndef SIBAWEL_H_
#define SIBAWEL_H_


// XMPP account
#define XMPP_JID "test_bot@localhost"
#define XMPP_PASS "1234567890"

// editable variables
#define PARENT_DIR "/mnt/7E8EEE0F8EEDBFAF/project/walet/walet-mocksibawel/storage"
#define SIBAWEL_DB_PATH PARENT_DIR "/sibawel"
#define MIN_THRESHOLD_TO_STORE 500


#define STORE_MAX_SECOND 3600 * 24  // store images in /dev/shm/walet.stream with given max capacity
#define FRAMERATE 60
#define RES_WIDTH 640
#define RES_HEIGHT 480
#define ISO 400

// non-editable variables
#define BRIGHTNESS 50
#define SHARPNESS 0
#define CONTRAST 0
#define SATURATION 0
#define SHUTTERSPEED 0
#define EXPOSURE_COMPENSATION 0


#endif /* SIBAWEL_H_ */
