AUTOMAKE_OPTIONS = subdir-objects

AM_CPPFLAGS = \
	-I../include -I$(top_srcdir)/include \
	-I../common -I$(top_srcdir)/common \
	@LIBCERROR_CPPFLAGS@ \
	@LIBCTHREADS_CPPFLAGS@ \
	@LIBCDATA_CPPFLAGS@ \
	@LIBCLOCALE_CPPFLAGS@ \
	@LIBCNOTIFY_CPPFLAGS@ \
	@LIBCSPLIT_CPPFLAGS@ \
	@LIBUNA_CPPFLAGS@ \
	@LIBCFILE_CPPFLAGS@ \
	@LIBCPATH_CPPFLAGS@ \
	@LIBBFIO_CPPFLAGS@ \
	@LIBFDATETIME_CPPFLAGS@ \
	@LIBFGUID_CPPFLAGS@ \
	@LIBFOLE_CPPFLAGS@ \
	@LIBFVALUE_CPPFLAGS@ \
	@LIBFWPS_CPPFLAGS@ \
	@PTHREAD_CPPFLAGS@ \
	@LIBOLECF_DLL_IMPORT@

BUILT_SOURCES = package.m4

check_AUTOTESTS = \
	test_library \
	test_manpages \
	test_tools

if HAVE_PYTHON_TESTS
check_AUTOTESTS += test_python_module
endif

check_SCRIPTS = \
	pyolecf_test_file.py \
	pyolecf_test_support.py

check_PROGRAMS = \
	olecf_test_allocation_table \
	olecf_test_compound_object_stream \
	olecf_test_debug \
	olecf_test_directory_entry \
	olecf_test_directory_list \
	olecf_test_directory_tree \
	olecf_test_error \
	olecf_test_file \
	olecf_test_file_header \
	olecf_test_io_handle \
	olecf_test_item \
	olecf_test_notify \
	olecf_test_property_section \
	olecf_test_property_set \
	olecf_test_property_set_stream \
	olecf_test_property_value \
	olecf_test_stream \
	olecf_test_support \
	olecf_test_tools_export_handle \
	olecf_test_tools_getopt \
	olecf_test_tools_info_handle \
	olecf_test_tools_log_handle \
	olecf_test_tools_mount_file_entry \
	olecf_test_tools_mount_file_system \
	olecf_test_tools_mount_handle \
	olecf_test_tools_mount_path_string \
	olecf_test_tools_output \
	olecf_test_tools_signal

olecf_test_allocation_table_SOURCES = \
	olecf_test_allocation_table.c \
	olecf_test_libcerror.h \
	olecf_test_libolecf.h \
	olecf_test_macros.h \
	olecf_test_memory.c olecf_test_memory.h \
	olecf_test_unused.h

olecf_test_allocation_table_LDADD = \
	../libolecf/libolecf.la \
	@LIBCERROR_LIBADD@

olecf_test_compound_object_stream_SOURCES = \
	olecf_test_compound_object_stream.c \
	olecf_test_data.c olecf_test_data.h \
	olecf_test_functions.c olecf_test_functions.h \
	olecf_test_libbfio.h \
	olecf_test_libcerror.h \
	olecf_test_libclocale.h \
	olecf_test_libcnotify.h \
	olecf_test_libolecf.h \
	olecf_test_libuna.h \
	olecf_test_macros.h \
	olecf_test_memory.c olecf_test_memory.h \
	olecf_test_unused.h

olecf_test_compound_object_stream_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libolecf/libolecf.la \
	@LIBCTHREADS_LIBADD@ \
	@LIBCERROR_LIBADD@ \
	@PTHREAD_LIBADD@

olecf_test_debug_SOURCES = \
	olecf_test_debug.c \
	olecf_test_functions.c olecf_test_functions.h \
	olecf_test_libbfio.h \
	olecf_test_libcerror.h \
	olecf_test_libclocale.h \
	olecf_test_libcnotify.h \
	olecf_test_libolecf.h \
	olecf_test_libuna.h \
	olecf_test_macros.h \
	olecf_test_memory.c olecf_test_memory.h \
	olecf_test_unused.h

olecf_test_debug_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libolecf/libolecf.la \
	@LIBCERROR_LIBADD@

olecf_test_directory_entry_SOURCES = \
	olecf_test_directory_entry.c \
	olecf_test_libcdata.h \
	olecf_test_libcerror.h \
	olecf_test_libolecf.h \
	olecf_test_macros.h \
	olecf_test_memory.c olecf_test_memory.h \
	olecf_test_unused.h

olecf_test_directory_entry_LDADD = \
	../libolecf/libolecf.la \
	@LIBCERROR_LIBADD@

olecf_test_directory_list_SOURCES = \
	olecf_test_directory_list.c \
	olecf_test_libcdata.h \
	olecf_test_libcerror.h \
	olecf_test_libolecf.h \
	olecf_test_macros.h \
	olecf_test_unused.h

olecf_test_directory_list_LDADD = \
	@LIBCDATA_LIBADD@ \
	../libolecf/libolecf.la \
	@LIBCERROR_LIBADD@

olecf_test_directory_tree_SOURCES = \
	olecf_test_directory_tree.c \
	olecf_test_libcdata.h \
	olecf_test_libcerror.h \
	olecf_test_libolecf.h \
	olecf_test_macros.h \
	olecf_test_memory.c olecf_test_memory.h \
	olecf_test_unused.h

olecf_test_directory_tree_LDADD = \
	@LIBCDATA_LIBADD@ \
	../libolecf/libolecf.la \
	@LIBCERROR_LIBADD@

olecf_test_error_SOURCES = \
	olecf_test_error.c \
	olecf_test_libolecf.h \
	olecf_test_macros.h \
	olecf_test_unused.h

olecf_test_error_LDADD = \
	../libolecf/libolecf.la

olecf_test_file_SOURCES = \
	olecf_test_data.c olecf_test_data.h \
	olecf_test_file.c \
	olecf_test_functions.c olecf_test_functions.h \
	olecf_test_getopt.c olecf_test_getopt.h \
	olecf_test_libbfio.h \
	olecf_test_libcerror.h \
	olecf_test_libclocale.h \
	olecf_test_libcnotify.h \
	olecf_test_libolecf.h \
	olecf_test_libuna.h \
	olecf_test_macros.h \
	olecf_test_memory.c olecf_test_memory.h \
	olecf_test_unused.h

olecf_test_file_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libolecf/libolecf.la \
	@LIBCTHREADS_LIBADD@ \
	@LIBCERROR_LIBADD@ \
	@PTHREAD_LIBADD@

olecf_test_file_header_SOURCES = \
	olecf_test_file_header.c \
	olecf_test_functions.c olecf_test_functions.h \
	olecf_test_libbfio.h \
	olecf_test_libcerror.h \
	olecf_test_libolecf.h \
	olecf_test_macros.h \
	olecf_test_memory.c olecf_test_memory.h \
	olecf_test_unused.h

olecf_test_file_header_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libolecf/libolecf.la \
	@LIBCERROR_LIBADD@

olecf_test_io_handle_SOURCES = \
	olecf_test_data.c olecf_test_data.h \
	olecf_test_functions.c olecf_test_functions.h \
	olecf_test_io_handle.c \
	olecf_test_libbfio.h \
	olecf_test_libcdata.h \
	olecf_test_libcerror.h \
	olecf_test_libclocale.h \
	olecf_test_libcnotify.h \
	olecf_test_libolecf.h \
	olecf_test_libuna.h \
	olecf_test_macros.h \
	olecf_test_memory.c olecf_test_memory.h \
	olecf_test_unused.h

olecf_test_io_handle_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libolecf/libolecf.la \
	@LIBCTHREADS_LIBADD@ \
	@LIBCERROR_LIBADD@ \
	@PTHREAD_LIBADD@

olecf_test_item_SOURCES = \
	olecf_test_data.c olecf_test_data.h \
	olecf_test_functions.c olecf_test_functions.h \
	olecf_test_item.c \
	olecf_test_libbfio.h \
	olecf_test_libcerror.h \
	olecf_test_libclocale.h \
	olecf_test_libcnotify.h \
	olecf_test_libolecf.h \
	olecf_test_libuna.h \
	olecf_test_macros.h \
	olecf_test_memory.c olecf_test_memory.h \
	olecf_test_unused.h

olecf_test_item_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libolecf/libolecf.la \
	@LIBCTHREADS_LIBADD@ \
	@LIBCERROR_LIBADD@ \
	@PTHREAD_LIBADD@

olecf_test_notify_SOURCES = \
	olecf_test_function_hooks.c olecf_test_function_hooks.h \
	olecf_test_libcerror.h \
	olecf_test_libolecf.h \
	olecf_test_macros.h \
	olecf_test_notify.c \
	olecf_test_unused.h

olecf_test_notify_LDADD = \
	../libolecf/libolecf.la \
	@LIBCERROR_LIBADD@

olecf_test_property_section_SOURCES = \
	olecf_test_data.c olecf_test_data.h \
	olecf_test_functions.c olecf_test_functions.h \
	olecf_test_libbfio.h \
	olecf_test_libcerror.h \
	olecf_test_libclocale.h \
	olecf_test_libcnotify.h \
	olecf_test_libolecf.h \
	olecf_test_libuna.h \
	olecf_test_macros.h \
	olecf_test_memory.c olecf_test_memory.h \
	olecf_test_property_section.c \
	olecf_test_unused.h

olecf_test_property_section_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libolecf/libolecf.la \
	@LIBCTHREADS_LIBADD@ \
	@LIBCERROR_LIBADD@ \
	@PTHREAD_LIBADD@

olecf_test_property_set_SOURCES = \
	olecf_test_data.c olecf_test_data.h \
	olecf_test_functions.c olecf_test_functions.h \
	olecf_test_libbfio.h \
	olecf_test_libcerror.h \
	olecf_test_libclocale.h \
	olecf_test_libcnotify.h \
	olecf_test_libolecf.h \
	olecf_test_libuna.h \
	olecf_test_macros.h \
	olecf_test_memory.c olecf_test_memory.h \
	olecf_test_property_set.c \
	olecf_test_unused.h

olecf_test_property_set_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libolecf/libolecf.la \
	@LIBCTHREADS_LIBADD@ \
	@LIBCERROR_LIBADD@ \
	@PTHREAD_LIBADD@

olecf_test_property_set_stream_SOURCES = \
	olecf_test_data.c olecf_test_data.h \
	olecf_test_functions.c olecf_test_functions.h \
	olecf_test_libbfio.h \
	olecf_test_libcerror.h \
	olecf_test_libclocale.h \
	olecf_test_libcnotify.h \
	olecf_test_libolecf.h \
	olecf_test_libuna.h \
	olecf_test_macros.h \
	olecf_test_memory.c olecf_test_memory.h \
	olecf_test_property_set_stream.c \
	olecf_test_unused.h

olecf_test_property_set_stream_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libolecf/libolecf.la \
	@LIBCTHREADS_LIBADD@ \
	@LIBCERROR_LIBADD@ \
	@PTHREAD_LIBADD@

olecf_test_property_value_SOURCES = \
	olecf_test_data.c olecf_test_data.h \
	olecf_test_functions.c olecf_test_functions.h \
	olecf_test_libbfio.h \
	olecf_test_libcerror.h \
	olecf_test_libclocale.h \
	olecf_test_libcnotify.h \
	olecf_test_libolecf.h \
	olecf_test_libuna.h \
	olecf_test_macros.h \
	olecf_test_memory.c olecf_test_memory.h \
	olecf_test_property_value.c \
	olecf_test_unused.h

olecf_test_property_value_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libolecf/libolecf.la \
	@LIBCTHREADS_LIBADD@ \
	@LIBCERROR_LIBADD@ \
	@PTHREAD_LIBADD@

olecf_test_stream_SOURCES = \
	olecf_test_data.c olecf_test_data.h \
	olecf_test_functions.c olecf_test_functions.h \
	olecf_test_libbfio.h \
	olecf_test_libcerror.h \
	olecf_test_libclocale.h \
	olecf_test_libcnotify.h \
	olecf_test_libolecf.h \
	olecf_test_libuna.h \
	olecf_test_macros.h \
	olecf_test_stream.c \
	olecf_test_unused.h

olecf_test_stream_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libolecf/libolecf.la \
	@LIBCTHREADS_LIBADD@ \
	@LIBCERROR_LIBADD@ \
	@PTHREAD_LIBADD@

olecf_test_support_SOURCES = \
	olecf_test_functions.c olecf_test_functions.h \
	olecf_test_getopt.c olecf_test_getopt.h \
	olecf_test_libbfio.h \
	olecf_test_libcerror.h \
	olecf_test_libclocale.h \
	olecf_test_libcnotify.h \
	olecf_test_libolecf.h \
	olecf_test_libuna.h \
	olecf_test_macros.h \
	olecf_test_memory.c olecf_test_memory.h \
	olecf_test_support.c \
	olecf_test_unused.h

olecf_test_support_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libolecf/libolecf.la \
	@LIBCERROR_LIBADD@

olecf_test_tools_export_handle_SOURCES = \
	../olecftools/export_handle.c ../olecftools/export_handle.h \
	../olecftools/log_handle.c ../olecftools/log_handle.h \
	olecf_test_data.c olecf_test_data.h \
	olecf_test_libcerror.h \
	olecf_test_libolecf.h \
	olecf_test_macros.h \
	olecf_test_memory.c olecf_test_memory.h \
	olecf_test_tools_export_handle.c \
	olecf_test_unused.h

olecf_test_tools_export_handle_LDADD = \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	../libolecf/libolecf.la \
	@LIBCERROR_LIBADD@

olecf_test_tools_getopt_SOURCES = \
	../olecftools/olecftools_getopt.c ../olecftools/olecftools_getopt.h \
	olecf_test_macros.h \
	olecf_test_tools_getopt.c \
	olecf_test_unused.h

olecf_test_tools_getopt_LDADD = \
	@LIBCNOTIFY_LIBADD@ \
	../libolecf/libolecf.la \
	@LIBCERROR_LIBADD@

olecf_test_tools_info_handle_SOURCES = \
	../olecftools/info_handle.c ../olecftools/info_handle.h \
	olecf_test_data.c olecf_test_data.h \
	olecf_test_libcerror.h \
	olecf_test_libolecf.h \
	olecf_test_macros.h \
	olecf_test_memory.c olecf_test_memory.h \
	olecf_test_tools_info_handle.c \
	olecf_test_unused.h

olecf_test_tools_info_handle_LDADD = \
	@LIBFOLE_LIBADD@ \
	@LIBFGUID_LIBADD@ \
	@LIBFDATETIME_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	../libolecf/libolecf.la \
	@LIBCERROR_LIBADD@

olecf_test_tools_log_handle_SOURCES = \
	../olecftools/log_handle.c ../olecftools/log_handle.h \
	olecf_test_libcerror.h \
	olecf_test_macros.h \
	olecf_test_memory.c olecf_test_memory.h \
	olecf_test_tools_log_handle.c \
	olecf_test_unused.h

olecf_test_tools_log_handle_LDADD = \
	../libolecf/libolecf.la \
	@LIBCERROR_LIBADD@

olecf_test_tools_mount_file_entry_SOURCES = \
	../olecftools/mount_file_entry.c ../olecftools/mount_file_entry.h \
	../olecftools/mount_file_system.c ../olecftools/mount_file_system.h \
	../olecftools/mount_path_string.c ../olecftools/mount_path_string.h \
	olecf_test_data.c olecf_test_data.h \
	olecf_test_functions.c olecf_test_functions.h \
	olecf_test_libbfio.h \
	olecf_test_libcerror.h \
	olecf_test_libclocale.h \
	olecf_test_libcnotify.h \
	olecf_test_libolecf.h \
	olecf_test_libuna.h \
	olecf_test_macros.h \
	olecf_test_memory.c olecf_test_memory.h \
	olecf_test_tools_mount_file_entry.c \
	olecf_test_unused.h

olecf_test_tools_mount_file_entry_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libolecf/libolecf.la \
	@LIBCTHREADS_LIBADD@ \
	@LIBCERROR_LIBADD@ \
	@PTHREAD_LIBADD@

olecf_test_tools_mount_file_system_SOURCES = \
	../olecftools/mount_file_system.c ../olecftools/mount_file_system.h \
	../olecftools/mount_path_string.c ../olecftools/mount_path_string.h \
	olecf_test_data.c olecf_test_data.h \
	olecf_test_functions.c olecf_test_functions.h \
	olecf_test_libbfio.h \
	olecf_test_libcerror.h \
	olecf_test_libclocale.h \
	olecf_test_libcnotify.h \
	olecf_test_libcpath.h \
	olecf_test_libolecf.h \
	olecf_test_libuna.h \
	olecf_test_macros.h \
	olecf_test_memory.c olecf_test_memory.h \
	olecf_test_tools_mount_file_system.c \
	olecf_test_unused.h

olecf_test_tools_mount_file_system_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libolecf/libolecf.la \
	@LIBCTHREADS_LIBADD@ \
	@LIBCERROR_LIBADD@ \
	@PTHREAD_LIBADD@

olecf_test_tools_mount_handle_SOURCES = \
	../olecftools/mount_file_entry.c ../olecftools/mount_file_entry.h \
	../olecftools/mount_file_system.c ../olecftools/mount_file_system.h \
	../olecftools/mount_handle.c ../olecftools/mount_handle.h \
	../olecftools/mount_path_string.c ../olecftools/mount_path_string.h \
	olecf_test_data.c olecf_test_data.h \
	olecf_test_libcerror.h \
	olecf_test_libcpath.h \
	olecf_test_libolecf.h \
	olecf_test_macros.h \
	olecf_test_memory.c olecf_test_memory.h \
	olecf_test_tools_mount_handle.c \
	olecf_test_unused.h

olecf_test_tools_mount_handle_LDADD = \
	@LIBUNA_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	../libolecf/libolecf.la \
	@LIBCERROR_LIBADD@

olecf_test_tools_mount_path_string_SOURCES = \
	../olecftools/mount_path_string.c ../olecftools/mount_path_string.h \
	olecf_test_libcerror.h \
	olecf_test_libcpath.h \
	olecf_test_macros.h \
	olecf_test_memory.c olecf_test_memory.h \
	olecf_test_tools_mount_path_string.c \
	olecf_test_unused.h

olecf_test_tools_mount_path_string_LDADD = \
	@LIBUNA_LIBADD@ \
	../libolecf/libolecf.la \
	@LIBCERROR_LIBADD@

olecf_test_tools_output_SOURCES = \
	../olecftools/olecftools_output.c ../olecftools/olecftools_output.h \
	olecf_test_libcerror.h \
	olecf_test_macros.h \
	olecf_test_tools_output.c \
	olecf_test_unused.h

olecf_test_tools_output_LDADD = \
	../libolecf/libolecf.la \
	@LIBCERROR_LIBADD@ \
	@LIBINTL@

olecf_test_tools_signal_SOURCES = \
	../olecftools/olecftools_signal.c ../olecftools/olecftools_signal.h \
	olecf_test_function_hooks.c olecf_test_function_hooks.h \
	olecf_test_libcerror.h \
	olecf_test_macros.h \
	olecf_test_tools_signal.c \
	olecf_test_unused.h

olecf_test_tools_signal_LDADD = \
	../libolecf/libolecf.la \
	@LIBCERROR_LIBADD@

AUTOM4TE = autom4te
AUTOTEST = $(AUTOM4TE) --language=autotest

SUFFIXES = .at

.at:
	$(AM_V_GEN)rm -f $@ $@.tmp; \
	$(AUTOTEST) -I '$(srcdir)' -o $@.tmp $< && \
	mv $@.tmp $@

atconfig: $(top_builddir)/config.status
	cd $(top_builddir) && $(SHELL) ./config.status tests/$@

check-build: $(check_PROGRAMS)

check-local: $(check_AUTOTESTS)
	@fail=0; \
	for test_suite in $(check_AUTOTESTS); do \
		$(AM_TESTS_ENVIRONMENT) $(SHELL) "./$$test_suite" $(TESTSUITEFLAGS) || fail=1; \
		echo ""; \
	done; \
	exit $$fail

clean-local:
	for test_suite in $(check_AUTOTESTS); do \
		test ! -f "$$test_suite" || $(SHELL) "./$$test_suite" --clean; \
	done

package.m4: $(top_srcdir)/configure.ac
	$(AM_V_GEN):; \
	{ \
	  echo 'm4_define([AT_PACKAGE_NAME], [$(PACKAGE_NAME)])' ; \
	  echo 'm4_define([AT_PACKAGE_TARNAME], [$(PACKAGE_TARNAME)])' ; \
	  echo 'm4_define([AT_PACKAGE_VERSION], [$(PACKAGE_VERSION)])' ; \
	  echo 'm4_define([AT_PACKAGE_STRING], [$(PACKAGE_STRING)])' ; \
	  echo 'm4_define([AT_PACKAGE_BUGREPORT], [$(PACKAGE_BUGREPORT)])' ; \
	} > $@

test_inputs_libolecf.at: generate_test_inputs.sh
	$(SHELL) $(srcdir)/generate_test_inputs.sh $(PACKAGE_NAME) libolecf

test_inputs_pyolecf.at: generate_test_inputs.sh
	$(SHELL) $(srcdir)/generate_test_inputs.sh $(PACKAGE_NAME) pyolecf

test_inputs_olecfinfo.at: generate_test_inputs.sh
	$(SHELL) $(srcdir)/generate_test_inputs.sh $(PACKAGE_NAME) olecfinfo

test_inputs_olecfexport.at: generate_test_inputs.sh
	$(SHELL) $(srcdir)/generate_test_inputs.sh $(PACKAGE_NAME) olecfexport

test_library: \
	package.m4 \
	test_inputs_libolecf.at \
	test_library.at \
	test_macros.at

test_manpages: \
	package.m4 \
	test_manpages.at

test_python_module: \
	package.m4 \
	test_inputs_pyolecf.at \
	test_macros.at \
	test_python_module.at

test_tools: \
	package.m4 \
	test_inputs_olecfexport.at \
	test_inputs_olecfinfo.at \
	test_macros.at \
	test_tools.at

EXTRA_DIST = \
	$(check_SCRIPTS) \
	generate_test_inputs.sh \
	package.m4 \
	test_library.at \
	test_macros.at \
	test_manpages.at \
	test_python_module.at \
	test_tools.at

CLEANFILES = \
	$(check_AUTOTESTS) \
	*.exe \
	*.tmp \
	notify_stream.log \
	test_inputs_*.at

DISTCLEANFILES = \
	*.log \
	atconfig \
	Makefile \
	Makefile.in

