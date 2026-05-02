add_library(mxsvars SHARED
  mxsvarsfilter.cc
  mxsvarssession.cc)
target_link_libraries(mxsvars maxscale-common)
set_target_properties(mxsvars PROPERTIES VERSION "1.0.0" LINK_FLAGS -Wl,-z,defs)
install_module(mxsvars core)
