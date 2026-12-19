# --- Desktop file -----------------------------------------------------------

desktop_in = configure_file(
  input: 'org.gnome.gitlab.dqpb.GMetronome.desktop.in.in',
  output: 'org.gnome.gitlab.dqpb.GMetronome.desktop.in',
  configuration: conf,
)

desktop_file = i18n.merge_file(
  input: desktop_in,
  output: '@0@.desktop'.format(package_id),
  type: 'desktop',
  po_dir: '../po',
  install: true,
  install_dir: get_option('datadir') / 'applications',
)

# --- AppStream metainfo -----------------------------------------------------

metainfo_in = configure_file(
  input: 'org.gnome.gitlab.dqpb.GMetronome.metainfo.xml.in.in',
  output: 'org.gnome.gitlab.dqpb.GMetronome.metainfo.xml.in',
  configuration: conf,
)

metainfo_file = i18n.merge_file(
  input: metainfo_in,
  output: '@0@.metainfo.xml'.format(package_id),
  type: 'xml',
  po_dir: '../po',
  install: true,
  install_dir: get_option('datadir') / 'metainfo',
)

# --- Icons ------------------------------------------------------------------

install_subdir('icons',
  install_dir: get_option('datadir') / 'icons' / 'hicolor',
  strip_directory: false,
)

# --- GSettings schema -------------------------------------------------------

gschema_file = configure_file(
  input: 'org.gnome.gitlab.dqpb.GMetronome.gschema.xml.in',
  output: '@0@.gschema.xml'.format(package_id),
  configuration: gschema_conf,
)

install_data(gschema_file,
  install_dir: get_option('datadir') / 'glib-2.0' / 'schemas',
)

