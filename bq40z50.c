#include "bq40z50.h"


#define READ_DELAY 2000

void bq_init(bq40z50_chip *chip, uint8_t addr, const smbus_ops *ops) {
    chip->slave_addr = addr;
    chip->smbus = ops;
}

int16_t bq_read_temp(bq40z50_chip *chip) {
    uint16_t t = 0;
    chip->smbus->delay_us(READ_DELAY);
    if (chip->smbus->read_u16(chip->slave_addr, SBS_CMD_TEMPERATURE, &t) != 0) {
        return 0;
    }
    return (int16_t) (t - 2731.5);
}

uint16_t bq_read_voltage(bq40z50_chip *chip) {
    uint16_t v = 0;
    chip->smbus->delay_us(READ_DELAY);
    if (chip->smbus->read_u16(chip->slave_addr, SBS_CMD_VOLTAGE, &v) != 0) {
        return 0;
    }
    return v;
}

int32_t bq_read_current(bq40z50_chip *chip) {
    uint16_t i = 0;
    chip->smbus->delay_us(READ_DELAY);
    if (chip->smbus->read_u16(chip->slave_addr, SBS_CMD_CURRENT, &i) != 0) {
        return 0;
    }

    return (int16_t) i;
}

uint8_t bq_read_RelativeStateOfCharge(bq40z50_chip *chip) {
    uint16_t p = 0;
    chip->smbus->delay_us(READ_DELAY);
    if (chip->smbus->read_u16(chip->slave_addr,
                              SBS_CMD_RELATIVE_STATE_OF_CHARGE, &p) != 0) {
        return 0;
    }
    return (uint8_t) p;
}

uint16_t bq_read_FullChargeCapacity(bq40z50_chip *chip) {
    uint16_t cap = 0;
    chip->smbus->delay_us(READ_DELAY);
    if (chip->smbus->read_u16(chip->slave_addr, SBS_CMD_FULL_CHARGE_CAPACITY, &cap) != 0) {
        return 0;
    }
    return cap;
}

uint16_t bq_read_BatteryStatus(bq40z50_chip *chip) {
    uint16_t status = 0;
    chip->smbus->delay_us(READ_DELAY);
    if (chip->smbus->read_u16(chip->slave_addr, SBS_CMD_BATTERY_STATUS,
                              &status)) {
        return 0;
    }
    return status;
}
