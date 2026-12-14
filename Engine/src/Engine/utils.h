#pragma once
#include <Platform/platformAPI.h>
#include <Engine/Engine.h>

namespace PH::Engine {

	inline Engine::String getFileNameFileDialog(const char* filter, PH::uint32 dialogflags) {
		char buffer[256];

		PH::Platform::OpenFileDialogInfo i{};
		i.filter = filter;
		i.flags = dialogflags;
		i.read = false;
		i.resultbuffer = buffer;
		i.resultbuffersize = 256;
		i.startingdir = nullptr;

		if (PH::Platform::openFileDialog(i)) {
			return Engine::String::create(buffer);
		}

		return Engine::String::create("");
	}

	/// <summary>
	/// retrieves a filename with the use of a file dialog
	/// </summary>
	/// <param name="filter">filter for allowed filenames eg *.png</param>
	/// <returns></returns>
	inline Engine::String getFileNameFileDialog(const char* filter) {
		return getFileNameFileDialog(filter, PH_DIALOG_FILEMUSTEXIST);
	}

	inline Engine::String getRelativeFileNameFileDialog(const char* filter, const char* startingdir, PH::uint32 filedialogflags) {
		char buffer[256];

		PH::Platform::OpenFileDialogInfo i{};
		i.filter = filter;
		i.flags = filedialogflags;
		i.read = false;
		i.resultbuffer = buffer;
		i.resultbuffersize = 256;
		i.startingdir = startingdir;

		if (PH::Platform::openFileDialog(i)) {
			auto r = Engine::String::create(buffer);

			r.replace('\\', '/');
			Base::MakeRelative(&r, startingdir);
			return r;
		}

		return Engine::String::create("");
	}

	inline Engine::String getRelativeFileNameFileDialog(const char* filter, const char* startingdir) {
		return getRelativeFileNameFileDialog(filter, startingdir, PH_DIALOG_FILEMUSTEXIST);
	}

	bool32 getFileNameFileDialog(const char* filter, char* buffer, sizeptr buffersize) {

		PH::Platform::OpenFileDialogInfo i{};
		i.filter = filter;
		i.flags = PH_DIALOG_FILEMUSTEXIST;
		i.read = false;
		i.resultbuffer = buffer;
		i.resultbuffersize = buffersize;
		i.startingdir = nullptr;

		return PH::Platform::openFileDialog(i);
	}
}