
#
# Created on: 29.01.2014
#     Author: Holger Dahm
#
# This file is the default set of rules to compile a Pebble project.
#
# Feel free to customize this to your needs.
#
# Copyright (c) 2025 Mobile to Go <info@mobile-to-go.de>
#
# This program is free software: you can redistribute it and/or modify
# it under the terms of the GNU General Public License as published by
# the Free Software Foundation, either version 3 of the License, or
# (at your option) any later version.
#
# This program is distributed in the hope that it will be useful,
# but WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
# GNU General Public License for more details.
#
# You should have received a copy of the GNU General Public License
# along with this program.  If not, see <https://www.gnu.org/licenses/>. 
#

import json
import os
import datetime

top = '.'
out = 'build'

DATE = datetime.datetime.now().strftime('%d.%m.%Y')



def options(ctx):
    ctx.load('pebble_sdk')

def configure(ctx):
    ctx.load('pebble_sdk')

def build(ctx):
    ctx.load('pebble_sdk')

    try:
        os.remove('./src/generated/appinfo.h') if os.path.isfile('./src/generated/appinfo.h') else None
        os.remove('./src/generated/appmessage.h') if os.path.isfile('./src/generated/appmessage.h') else None
        os.remove('./src/js/pebble-js-app.js') if os.path.isfile('./src/js/pebble-js-app.js') else None
        # create pebble-js-app.js
        os.system('cd ./src/js/; browserify myfile.js -o pebble-js-app.js')
    except OSError as e:
        pass

    # Generate appinfo.h
    ctx(rule=generate_appinfo_c, source='./appinfo.json', target='../src/generated/appinfo.h')
    # Generate appmessage.h
    ctx(rule=generate_appmessage_c, source='./appinfo.json', target='../src/generated/appmessage.h')

    build_worker = os.path.exists('worker_src')
    binaries = []

    for p in ctx.env.TARGET_PLATFORMS:
        ctx.set_env(ctx.all_envs[p])
        app_elf='{}/pebble-app.elf'.format(ctx.env.BUILD_DIR)
        ctx.pbl_program(source=ctx.path.ant_glob('src/**/*.c'),
        target=app_elf)

        if build_worker:
            worker_elf='{}/pebble-worker.elf'.format(ctx.env.BUILD_DIR)
            binaries.append({'platform': p, 'app_elf': app_elf, 'worker_elf': worker_elf})
            ctx.pbl_worker(source=ctx.path.ant_glob('worker_src/**/*.c'),
            target=worker_elf)
        else:
            binaries.append({'platform': p, 'app_elf': app_elf})

    ctx.pbl_bundle(binaries=binaries, js=ctx.path.ant_glob('src/js/**/*.js'))

def generate_appinfo_c(task):
    ext_out = '.c'
    src = task.inputs[0].abspath()
    target = task.outputs[0].abspath()
    appinfo = json.load(open(src))

    f = open(target, 'w')
    f.write('/**\n')
    f.write(' * appinfo.h\n')
    f.write(' * Created on: {0}\n'.format(DATE))
    f.write(' *\n')
    f.write(' *     Author: Holger Dahm\n')
    f.write(' **/\n\n')
    f.write('#pragma once\n\n')
    f.write('#define VERSION_LABEL "InfoWatch V.{0}"\n'.format(appinfo["versionLabel"]))
    f.write('#define VERSION_CODE {0}\n\n'.format(appinfo["versionCode"]))
    f.write('#define UUID "{0}"\n\n'.format(appinfo["uuid"]))
    for key in appinfo['appKeys']:
        f.write('#define APP_KEY_{0} {1}\n'.format(key.upper(), appinfo['appKeys'][key]))
    f.close()

def generate_appmessage_c(task):
    ext_out = '.c'
    src = task.inputs[0].abspath()
    target = task.outputs[0].abspath()
    appinfo = json.load(open(src))

    f = open(target, 'w')
    f.write('/**\n')
    f.write(' * appmessage.h\n')
    f.write(' *\n')
    f.write(' * Created on: {0}\n'.format(DATE))
    f.write(' *     Author: Holger Dahm\n')
    f.write(' *\n')
    f.write(' * Copyright (c) 2025 Mobile to Go <info@mobile-to-go.de>\n')
    f.write(' *\n')
    f.write(' * This program is free software: you can redistribute it and/or modify\n')
    f.write(' * it under the terms of the GNU General Public License as published by\n')
    f.write(' * the Free Software Foundation, either version 3 of the License, or\n')
    f.write(' * (at your option) any later version.\n')
    f.write(' *\n')
    f.write(' * This program is distributed in the hope that it will be useful,\n')
    f.write(' * but WITHOUT ANY WARRANTY; without even the implied warranty of\n')
    f.write(' * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the\n')
    f.write(' * GNU General Public License for more details.\n')
    f.write(' *\n')
    f.write(' * You should have received a copy of the GNU General Public License\n')
    f.write(' * along with this program.  If not, see <https://www.gnu.org/licenses/>. \n')
    f.write(' **/\n\n')
    f.write('#pragma once\n\n')
    f.write('#include "appinfo.h"\n')
    f.write('\n\n// message tuples (outside of any method to prevent buffer overruns)\n')
    for key in appinfo['appKeys']:
        f.write('static Tuple *{0}Tuple = NULL;\n'.format(key))
    f.write('\n\n\n')
    f.write('// method to initialize all message tuples\n\n')
    f.write('static void setTuples(DictionaryIterator *iter) {\n')
    for key in appinfo['appKeys']:
        f.write('\t{0}Tuple = dict_find(iter, APP_KEY_{1});\n'.format(key, key.upper()))
    f.write('}\n')
    f.close()
