# PS4 filesystem services

## Path policy

The installed application is addressed at `/app0`; this is the package resource
root, not the current working directory. The OpenOrbis AudioOut sample reads a
packaged asset from `/app0/assets/...`:
[OpenOrbis audio-wav sample](https://github.com/OpenOrbis/OpenOrbis-PS4-Toolchain/blob/master/samples/audio-wav/audio-wav/main.cpp).
`ultramodern::platform::ps4::resolve_resource_path()` roots resource paths
there and rejects absolute paths and `..` components. Treat `/app0` as
read-only.

Persistent files belong on a SaveData mount. `SaveDataMount` calls
`sceSaveDataInitialize3(0)`, mounts with `sceSaveDataMount2()` using
`RDWR | CREATE2`, and uses the mount path returned by the SDK rather than
assuming a fixed path or writable current directory. The user ID, SaveData
directory name, and block reservation are supplied by the application; the
mount API associates the SaveData with the installed title. The SDK header
sets the valid block range to 96 through 32768 blocks.

The PS4 bootstrap should obtain the current user with UserService, then call:

```cpp
recomp::initialize_ps4_storage(user_id, "stadium-data", requested_blocks);
```

This registers the returned mount path through the existing
`recomp::register_config_path()` seam. Existing `librecomp` streams and
`std::filesystem` operations then store configuration, mods, and game saves
under that persistent root. Packaged resources remain under `/app0`; do not
redirect them into SaveData. Call `recomp::shutdown_ps4_storage()` on orderly
shutdown to unmount.

## Limitations

- The application must choose its SaveData directory and block reservation;
  none is hard-coded as a project title ID or assumed quota.
- The runtime does not make `/app0` writable or use the process working
  directory as a fallback.
- SaveData creation, persistence across launches, and unmounting have not been
  run on a PS4. Compilation and linking do not establish those behaviors.
- The desktop runner's resource-loading/bootstrap code is not replaced in this
  phase. A PS4 entry point must call the path helpers and storage bootstrap
  instead of using `std::filesystem::current_path()`.

## Validation

The host test exercises POSIX open, read, write, close, missing-path errors,
and `/app0` path validation. The OpenOrbis build compiles and links the
SaveData adapter and its imports. Hardware SaveData tests remain pending.
