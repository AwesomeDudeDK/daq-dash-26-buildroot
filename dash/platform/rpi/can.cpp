#include "ui/car_config.hpp"

#include <okay/okay.hpp>

#include <can/can_dbc.hpp>
#include <chrono>
#include <mutex>
#include <nfr_can/CAN_interface.hpp>
#include <nfr_can/MCP2515.hpp>
#include <platform/can.hpp>
#include <platform/input_manager.hpp>
#include <platform/interfaces.hpp>
#include <platform/rpi/gpio_manager.hpp>
#include <thread>

namespace dash {

// MCP2515 CS is wired to SPI0 CE0 (GPIO 8), which spidev drives per transfer.
// Each MCP2515 command is a single transfer, so the driver's select() can be a no-op.
struct HardwareChipSelect : public IGpio {
    bool gpio_write(GpioLevel) override { return true; }
    bool gpio_read(GpioLevel& out) override {
        out = GpioLevel::G_UNDEF;
        return false;
    }
};

static SPI s_canSpi;
static HardwareChipSelect s_canCS;
static Clock s_canClock;
static std::uint32_t s_lastCANUpdate;

void CANManager::initialize() {
    std::thread workerThread([this]() {
        okay::Engine.logger.debug("CANManager::initialize()");
        GPIOManager::instance().tick();
        dbc::driveBus.set_driver(std::make_unique<MCP2515>(s_canSpi, s_canCS, s_canClock));

        BaudRate baud500k = BaudRate::kBaud500K;
        if (!dbc::driveBus.init(baud500k)) {
            okay::Engine.logger.error("Failed to initialize CAN bus");
            while (true) {
                std::this_thread::sleep_for(std::chrono::milliseconds(500));
            }
        }

        okay::Engine.logger.debug("CANManager::initialize() finished!");

        while (true) {
            GPIOManager::instance().tick();
            InputManager::instance().tick();
            dbc::driveBus.tick_bus();

            MCP2515* driver = static_cast<MCP2515*>(dbc::driveBus.get_driver());
            driver->updateMissCounter();

            uint32_t now = okay::Engine.time->timeSinceStartMs();
            if (now - s_lastCANUpdate > 1000) {
                s_lastCANUpdate = now;
                CarConfig::get().transmitConfig();
            }
        }
    });

    workerThread.detach();
}

void CANManager::tick() {}

}  // namespace dash
