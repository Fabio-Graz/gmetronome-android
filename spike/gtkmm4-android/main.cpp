/*
 * Minimal gtkmm4 Android spike.
 *
 * Tests:
 *   1. gtkmm4 builds and runs on Android.
 *   2. Touch input works (button click).
 *   3. Gtk::DrawingArea + Cairo drawing works.
 *   4. Gio::Settings read/write works.
 */

#include <gtkmm.h>
#include <giomm.h>
#include <iostream>

class SpikeWindow : public Gtk::Window
{
public:
  SpikeWindow()
  {
    set_title("gtkmm4 Android Spike");
    set_default_size(400, 300);

    // --- Label + Button (touch input test) ---
    label_.set_text("Counter: 0");
    label_.set_margin(10);

    button_.set_label("Tap me");
    button_.set_margin(10);
    button_.signal_clicked().connect(sigc::mem_fun(*this, &SpikeWindow::on_button_clicked));

    // --- DrawingArea (Cairo drawing test) ---
    drawing_area_.set_content_width(200);
    drawing_area_.set_content_height(100);
    drawing_area_.set_margin(10);
    drawing_area_.set_draw_func(sigc::mem_fun(*this, &SpikeWindow::on_draw));

    // --- Layout ---
    box_.set_orientation(Gtk::Orientation::VERTICAL);
    box_.append(label_);
    box_.append(button_);
    box_.append(drawing_area_);
    set_child(box_);

    // --- Gio::Settings (settings test) ---
    try {
      settings_ = Gio::Settings::create("org.example.Gtkmm4Spike");
      counter_ = settings_->get_int("counter");
      std::cout << "Spike: loaded counter from settings: " << counter_ << std::endl;
    } catch (const Glib::Error& e) {
      std::cerr << "Spike: Gio::Settings failed: " << e.what() << std::endl;
      counter_ = 0;
    }

    update_label();
  }

private:
  Gtk::Box box_{Gtk::Orientation::VERTICAL};
  Gtk::Label label_;
  Gtk::Button button_;
  Gtk::DrawingArea drawing_area_;
  Glib::RefPtr<Gio::Settings> settings_;
  int counter_{0};

  void update_label()
  {
    label_.set_text("Counter: " + std::to_string(counter_));
  }

  void on_button_clicked()
  {
    ++counter_;
    update_label();

    if (settings_) {
      try {
        settings_->set_int("counter", counter_);
      } catch (const Glib::Error& e) {
        std::cerr << "Spike: failed to write setting: " << e.what() << std::endl;
      }
    }
  }

  void on_draw(const Cairo::RefPtr<Cairo::Context>& cr, int width, int height)
  {
    // Draw a simple filled rectangle to verify Cairo works.
    cr->set_source_rgb(0.2, 0.6, 0.9);
    cr->rectangle(10, 10, width - 20, height - 20);
    cr->fill();

    // Draw some text.
    cr->set_source_rgb(1.0, 1.0, 1.0);
    cr->select_font_face("Sans", Cairo::ToyFontFace::Slant::NORMAL,
                         Cairo::ToyFontFace::Weight::BOLD);
    cr->set_font_size(20);
    cr->move_to(20, height / 2.0);
    cr->show_text("Cairo OK");
  }
};

class SpikeApp : public Gtk::Application
{
public:
  SpikeApp() : Gtk::Application("org.example.Gtkmm4Spike") {}

  static Glib::RefPtr<SpikeApp> create()
  {
    return Glib::RefPtr<SpikeApp>(new SpikeApp());
  }

protected:
  void on_activate() override
  {
    std::cout << "Spike: on_activate called" << std::endl;
    auto window = new SpikeWindow();
    add_window(*window);
    window->signal_hide().connect([window]() { delete window; });
    window->present();
  }
};

int main(int argc, char* argv[])
{
  std::cout << "Spike: starting gtkmm4 Android spike" << std::endl;
  auto app = SpikeApp::create();
  return app->run(argc, argv);
}
