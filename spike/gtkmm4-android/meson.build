project('gtkmm4-android-spike', 'cpp',
  version: '0.1.0',
  meson_version: '>= 0.59.0',
  default_options: [
    'cpp_std=c++17',
    'warning_level=1',
  ],
)

gtkmm_dep = dependency('gtkmm-4.0', version: '>= 4.0')
glib_dep = dependency('glib-2.0')
gio_dep = dependency('gio-2.0')

gnome = import('gnome')

# Compile the GSettings schema
gschema = gnome.compile_schemas(
  depend_files: files('org.example.Gtkmm4Spike.gschema.xml'),
)

executable('gtkmm4-spike',
  'main.cpp',
  gschema,
  dependencies: [gtkmm_dep, glib_dep, gio_dep],
  install: true,
  android_exe_type: 'application',
)

install_data('org.example.Gtkmm4Spike.metainfo.xml',
  install_dir: get_option('datadir') / 'metainfo',
)
