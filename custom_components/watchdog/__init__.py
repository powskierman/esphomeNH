import esphome.codegen as cg
import esphome.config_validation as cv

from esphome.components import esp32

DEPENDENCIES = ['esp32']

def to_code(config):
    cg.add_library('esp32', None)
    cg.add_define('USE_WATCHDOG')
    cg.add_source_file_path('watchdog.cpp')
