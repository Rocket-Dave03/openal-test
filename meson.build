project(
  'openal-test',
  'c',
  meson_version : '>= 1.3.0',
  version : '0.1',
  default_options : ['warning_level=3'],
)

dependencies = [
  dependency('openal')
]

exe = executable(
  'openal-test',
  'openal_test.c',
  dependencies : dependencies,
  install : true,
)
