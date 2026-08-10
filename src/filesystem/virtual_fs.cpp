#include "jitgit/filesystem/virtual_fs.h"

namespace jitgit::filesystem {

bool VirtualFs::init([[maybe_unused]] const MountOptions& options) {
    // TODO: Set up FUSE session, register operations, validate mount point
    options_ = options;
    return false;
}

int VirtualFs::mount() {
    // TODO: Enter FUSE event loop (blocking)
    // This will handle: lookup, getattr, readdir, open, read, release
    return -1;
}

void VirtualFs::unmount() {
    // TODO: Signal FUSE session to exit, cleanup
    mounted_ = false;
}

bool VirtualFs::is_mounted() const {
    return mounted_;
}

} // namespace jitgit::filesystem
