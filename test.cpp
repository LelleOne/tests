#include <hyprtoolkit/core/Backend.hpp>
#include <hyprtoolkit/window/Window.hpp>
#include <hyprtoolkit/element/Rectangle.hpp>
#include <hyprutils/memory/SharedPtr.hpp>
#include <hyprutils/memory/UniquePtr.hpp>

#define SP Hyprutils::Memory::CSharedPointer
#define WP Hyprutils::Memory::CWeakPointer
static SP<Hyprtoolkit::IBackend>             backend;
static SP<Hyprtoolkit::IWindow>              window;

int main(int argc, char** argv, char** envp){
    backend = Hyprtoolkit::IBackend::create();

    window = Hyprtoolkit::CWindowBuilder::begin()
                ->preferredSize({1080, 900})
                ->minSize({480, 480})
                ->maxSize({1280,1080})
                ->appTitle("test")
                ->appClass("hyprtoolkit-controls")
                ->commence();

    auto bg = Hyprtoolkit::CRectangleBuilder::begin()->color([] { return backend->getPalette()->m_colors.background; })->commence();

    window->m_rootElement->addChild(bg);

    window->m_events.closeRequest.listenStatic([w = WP<Hyprtoolkit::IWindow>{window}] {
        w->close();
        backend->destroy();
    });

    window->open();

    backend->enterLoop();

    return 0;
}
