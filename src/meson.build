gmetronome_sources = files(
  'About.cpp',
  'AccentButton.cpp',
  'AccentButtonGrid.cpp',
  'ActionBinding.cpp',
  'Action.cpp',
  'Application.cpp',
  'Audio.cpp',
  'AudioBackend.cpp',
  'AudioBackendDummy.cpp',
  'AudioBuffer.cpp',
  'Auxiliary.cpp',
  'Error.cpp',
  'Filter.cpp',
  'Generator.cpp',
  'LCD.cpp',
  'main.cpp',
  'MainWindow.cpp',
  'Message.cpp',
  'Meter.cpp',
  'Pendulum.cpp',
  'Physics.cpp',
  'Profile.cpp',
  'ProfileIOBase.cpp',
  'ProfileIOLocalXml.cpp',
  'ProfileListStore.cpp',
  'ProfileManager.cpp',
  'Settings.cpp',
  'SettingsDialog.cpp',
  'Shortcut.cpp',
  'SoundThemeEditor.cpp',
  'SynchronizableCtrl.cpp',
  'Synthesizer.cpp',
  'TapAnalyser.cpp',
  'Ticker.cpp',
  'Wavetable.cpp',
  'WavetableLibrary.cpp',
)

if have_alsa
  gmetronome_sources += files('Alsa.cpp')
endif
if have_oss
  gmetronome_sources += files('Oss.cpp')
endif
if have_pulseaudio
  gmetronome_sources += files('PulseAudio.cpp')
endif

# --- gresource --------------------------------------------------------------

gresource_xml = configure_file(
  input: 'resources/org.gnome.gitlab.dqpb.GMetronome.gresource.xml.in',
  output: '@0@.gresource.xml'.format(package_id),
  configuration: gresource_conf,
)

gresource = gnome.compile_resources(
  'gmetronome-resources',
  gresource_xml,
  source_dir: meson.current_source_dir() / 'resources',
  c_name: 'gmetronome',
)

# --- executable -------------------------------------------------------------

gmetronome_deps = [
  gtk_dep,
  gtkmm_dep,
  glib_dep,
  gmodule_dep,
]

if have_alsa
  gmetronome_deps += alsa_dep
endif
if have_pulseaudio
  gmetronome_deps += pulseaudio_dep
endif

executable('gmetronome',
  gmetronome_sources,
  gresource,
  dependencies: gmetronome_deps,
  include_directories: include_directories('.', '..'),
  cpp_args: ['-DHAVE_CONFIG_H'],
  install: true,
)
