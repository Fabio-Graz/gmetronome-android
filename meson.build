project('gmetronome', 'cpp',
  version: '0.5.2',
  license: 'GPL-3.0-or-later',
  meson_version: '>= 0.59.0',
  default_options: [
    'cpp_std=c++17',
    'warning_level=1',
  ],
)

package_id = 'org.gnome.gitlab.dqpb.GMetronome'
package_id_path = '/' + package_id.replace('.', '/')

gnome = import('gnome')
i18n = import('i18n')
pkgconfig = import('pkgconfig')

# --- Dependencies -----------------------------------------------------------

gtk_dep = dependency('gtk+-3.0', version: '>= 3.24')
gtkmm_dep = dependency('gtkmm-3.0', version: '>= 3.24')
glib_dep = dependency('glib-2.0')
gmodule_dep = dependency('gmodule-2.0')

# --- Audio backend options (mirror configure.ac) ----------------------------

alsa_opt = get_option('alsa')
oss_opt = get_option('oss')
pulseaudio_opt = get_option('pulseaudio')

alsa_dep = dependency('alsa', required: alsa_opt)
have_alsa = alsa_dep.found()

cpp_compiler = meson.get_compiler('cpp')
have_oss = cpp_compiler.has_header('sys/soundcard.h', required: oss_opt)

pulseaudio_dep = dependency('libpulse-simple', required: pulseaudio_opt)
have_pulseaudio = pulseaudio_dep.found()

default_audio_backend = get_option('default_audio_backend')
if default_audio_backend == 'auto'
  if have_pulseaudio
    default_audio_backend = 'pulseaudio'
  elif have_alsa
    default_audio_backend = 'alsa'
  elif have_oss
    default_audio_backend = 'oss'
  else
    default_audio_backend = 'none'
  endif
endif

# --- config.h ---------------------------------------------------------------

conf = configuration_data()
conf.set_quoted('PACKAGE', meson.project_name())
conf.set_quoted('PACKAGE_NAME', 'GMetronome')
conf.set_quoted('PACKAGE_VERSION', meson.project_version())
conf.set_quoted('VERSION', meson.project_version())
conf.set_quoted('PACKAGE_ID', package_id)
conf.set_quoted('PACKAGE_ID_PATH', package_id_path)
conf.set_quoted('GETTEXT_PACKAGE', 'gmetronome')
conf.set_quoted('PGRM_LOCALEDIR',
  get_option('prefix') / get_option('datadir') / 'locale')
conf.set_quoted('PACKAGE_URL', 'https://gitlab.gnome.org/dqpb/gmetronome')
conf.set_quoted('PACKAGE_BUGREPORT', 'https://gitlab.gnome.org/dqpb/gmetronome/issues')

if have_alsa
  conf.set('HAVE_ALSA', 1)
endif
if have_oss
  conf.set('HAVE_OSS', 1)
endif
if have_pulseaudio
  conf.set('HAVE_PULSEAUDIO', 1)
endif

if cpp_compiler.compiles('''
    #include <charconv>
    int main() {
      const char* s = "3.14"; double v;
      std::from_chars(s, s + 4, v);
      return 0;
    }
  ''')
  conf.set('HAVE_CPP_LIB_TO_CHARS', 1)
endif

if host_machine.endian() == 'big'
  conf.set('WORDS_BIGENDIAN', 1)
endif

configure_file(output: 'config.h', configuration: conf)

# --- gschema template substitutions -----------------------------------------

gschema_conf = configuration_data()
gschema_conf.set('GSCHEMAXML_DEFAULT_AUDIO_BACKEND', '\'' + default_audio_backend + '\'')
gschema_conf.set('GETTEXT_PACKAGE', 'gmetronome')
gschema_conf.set('PACKAGE_ID', package_id)
gschema_conf.set('PACKAGE_ID_PATH', package_id_path)
if have_alsa
  gschema_conf.set('GSCHEMAXML_ALSA_BEGIN', '')
  gschema_conf.set('GSCHEMAXML_ALSA_END', '')
else
  gschema_conf.set('GSCHEMAXML_ALSA_BEGIN', '<!--')
  gschema_conf.set('GSCHEMAXML_ALSA_END', '-->')
endif

if have_oss
  gschema_conf.set('GSCHEMAXML_OSS_BEGIN', '')
  gschema_conf.set('GSCHEMAXML_OSS_END', '')
else
  gschema_conf.set('GSCHEMAXML_OSS_BEGIN', '<!--')
  gschema_conf.set('GSCHEMAXML_OSS_END', '-->')
endif

if have_pulseaudio
  gschema_conf.set('GSCHEMAXML_PULSEAUDIO_BEGIN', '')
  gschema_conf.set('GSCHEMAXML_PULSEAUDIO_END', '')
else
  gschema_conf.set('GSCHEMAXML_PULSEAUDIO_BEGIN', '<!--')
  gschema_conf.set('GSCHEMAXML_PULSEAUDIO_END', '-->')
endif

# --- gresource template substitutions ---------------------------------------

xmllint = find_program('xmllint', required: false)
gresource_conf = configuration_data()
gresource_conf.set('PACKAGE_ID_PATH', package_id_path)
if xmllint.found()
  gresource_conf.set('XML_STRIPBLANKS', 'xml-stripblanks')
else
  gresource_conf.set('XML_STRIPBLANKS', '')
endif

# --- Subdirs ----------------------------------------------------------------

subdir('src')
subdir('data')
subdir('po')
