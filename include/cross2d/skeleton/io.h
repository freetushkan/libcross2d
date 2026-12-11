//
// Created by cpasjuste on 17/11/17.
//

#ifndef CROSS2D_IO_H
#define CROSS2D_IO_H

#include <cstdint>
#include <string>
#include <vector>
#include "cross2d/skeleton/sfml/Color.hpp"
#include "texture.h"
#include "utility.h"

#define C2D_IO_COPY_BUFFER_SIZE (256 * 1024)

namespace c2d {
    class Io {
    public:
        enum class Type {
            Unknown = 0,
            File = 1,
            Directory = 2
        };

        class File {
        public:
            File() = default;

            File(const std::string &name, const std::string &path,
                 Type type = Type::File, uint64_t size = 0) {
                this->name = name;
                this->path = path;
                this->type = type;
                this->size = size;
            }

            bool isFile() const {
                return type == Type::File;
            }

            std::string name;
            std::string path;
            uint64_t size = 0;
            Type type = Type::Unknown;
        };

        Io() = default;

        virtual ~Io() = default;

        ///
        /// \return read only data path
        virtual std::string getRomFsPath() {
            return "./";
        }

        ///
        /// \return read write data path
        virtual std::string getDataPath() {
            if (!m_data_path.empty()) return m_data_path;
            return "./";
        }

        virtual void setDataPath(const std::string &path) {
            m_data_path = path;
        }

        virtual File getFile(const std::string &) {
            return {};
        }

        virtual bool exist(const std::string &) {
            return false;
        };

        virtual size_t getSize(const std::string &) {
            return 0;
        };

        virtual Type getType(const std::string &) {
            return Type::Unknown;
        };

        virtual bool create(const std::string &) {
            return false;
        };

        virtual bool removeFile(const std::string &) {
            return false;
        };

        virtual bool removeDir(const std::string &) {
            return false;
        };

        virtual bool copy(const std::string &, const std::string &,
                          const std::function<void(File, File, float)> & = nullptr) {
            return false;
        }

        virtual std::vector<Io::File> getDirList(const std::string &, bool = false, bool = false) {
            return {};
        };

        virtual std::vector<File> findFiles(const std::string &, const std::vector<std::string> &,
                                            const std::string & = "", bool = true) {
            return {};
        }

        virtual size_t read(const std::string &, char *, size_t = 0, size_t = 0) {
            return -1;
        }

        virtual bool write(const std::string &, const char *, size_t) {
            return false;
        }

        static bool compare(const Io::File &a, const Io::File &b) {
            if (a.type == Type::Directory && b.type != Type::Directory) {
                return true;
            }
            if (a.type != Type::Directory && b.type == Type::Directory) {
                return false;
            }
            return Utility::toLower(a.name) < Utility::toLower(b.name);
        }

    protected:
        std::string m_data_path{};
    };
}

#endif //CROSS2D_IO_H
