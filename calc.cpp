#include <cctype>
#include <iostream>
#include <string>
#include <unordered_map>

#include <dlfcn.h>

#include "headers/utils.hpp"

namespace calc {
auto add(double a, double b) {
    return a + b;
}

auto subtract(double a, double b) {
    return a - b;
}
}   // namespace calc

struct PluginInfo {
    size_t numCommands;
    const char** commands;
};

class Calculator {
    std::unordered_map<std::string, void*> _plugins;
    std::unordered_map<std::string, PluginInfo> _pluginInfo;
    std::unordered_map<std::string, void (*)(std::string&)> _commands;

    void loadPlugin(const std::string& file) {
        auto it = _plugins.find(file);
        if (it != _plugins.end()) {
            std::cout << "Plugin already loaded: " << file << '\n';
            return;
        }

        // open library
        void* handle = dlopen(file.c_str(), RTLD_NOW);
        if (handle == nullptr) {
            std::cout << "Failed to load plugin: " << file << '\n';
            return;
        }

        dlerror();
        _plugins[file] = handle;

        const auto numCommands = reinterpret_cast<size_t*>(dlsym(handle, "numCommands"));
        const char** commands = reinterpret_cast<const char**>(dlsym(handle, "commands"));

        char* error = dlerror();
        if (error != nullptr) {
            std::cout << "Failed to load plugin resources: " << error << "\n";
            return;
        }

        for (size_t i = 0; i < *numCommands; ++i) {
            error = nullptr;
            auto cmd = reinterpret_cast<void (*)(std::string&)>(dlsym(handle, commands[i]));

            char* error = dlerror();
            if (error != nullptr) {
                std::cout << "Failed to load plugin resources: " << error << "\n";
                return;
            }

            _commands[commands[i]] = cmd;
        }

        _pluginInfo[file] = PluginInfo { *numCommands, commands };
    }

    void unloadPlugin(const std::string& file) {
        auto it = _plugins.find(file);
        if (it == _plugins.end()) {
            std::cout << "Plugin does not exist: " << file << '\n';
            return;
        }

        _plugins.erase(file);
        auto infoIt = _pluginInfo.find(file);
        if (infoIt == _pluginInfo.end()) {
            return;
        }

        auto info = infoIt->second;
        for (size_t i = 0; i < info.numCommands; ++i) {
            _commands.erase(info.commands[i]);
        }
        _pluginInfo.erase(infoIt);
    }

public:
    void execCommand(const std::string& cmd, std::string args) {
        if (cmd == "add") {
            auto [a, next] = utils::nextDouble(args);
            args = args.substr(std::min(args.size(), next));
            auto [b, _] = utils::nextDouble(args);

            std::cout << a << " + " << b << " = " << calc::add(a, b) << '\n';
        } else if (cmd == "sub") {
            auto [a, next] = utils::nextDouble(args);
            args = args.substr(std::min(args.size(), next));
            auto [b, _] = utils::nextDouble(args);

            std::cout << a << " - " << b << " = " << calc::subtract(a, b) << '\n';
        } else if (cmd == "plugin") {
            auto [subcmd, pos] = utils::nextString(args);
            args = args.substr(std::min(args.size(), pos));
            auto [name, _] = utils::nextString(args);

            if (subcmd == "load") {
                loadPlugin(name);
            } else if (subcmd == "unload") {
                unloadPlugin(name);
            } else {
                std::cout << "Unrecognized plugin command: " << subcmd << '\n';
            }
        } else if (cmd == "help") {
            std::cout << "Default Commands:\n";
            std::cout << "  add\n";
            std::cout << "  sub\n";

            for (const auto& p : _pluginInfo) {
                const PluginInfo& info = p.second;
                std::cout << p.first << '\n';
                for (size_t i = 0; i < info.numCommands; ++i) {
                    std::cout << "  " << info.commands[i] << '\n';
                }
            }
        } else {
            auto it = _commands.find(cmd);
            if (it == _commands.end()) {
                std::cout << "Unrecognized command: " << cmd << "\n";
                return;
            }

            // run the command
            (*(it->second))(args);
        }
    }
};

auto main() -> int {
    std::cout << "Calculator started\n";

    Calculator calculator;

    std::string args;
    do {
        std::cout << "> ";
        std::getline(std::cin, args);

        size_t i = 0;
        while (i < args.size() && args[i] != ' ') {
            ++i;
        }
        const std::string command = args.substr(0, i);
        if (i >= args.size()) {
            args.clear();
        } else {
            args = args.substr(i + 1);
        }

        if (command == "quit" || command == "q") {
            break;
        }

        calculator.execCommand(command, args);
    } while (true);

    return 0;
}
