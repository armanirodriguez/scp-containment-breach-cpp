#include "game.h"

void CatchErrors(std::string location) {
	int canwriteError = 0;
	std::string errStr = bbErrorLog();
	int errF = 0;
	if (Len(errStr) > 0) {
		if (FileType(ErrorFile) == 0) {
			errF = WriteFile(ErrorFile);
			WriteLine(errF, "An error occured in SCP - Containment Breach!");
			WriteLine(errF, "Version: " + VersionNumber);
			WriteLine(errF, "Save compatible version: " + CompatibleNumber);
			WriteLine(errF, "Date and time: " + CurrentDate() + " at " + CurrentTime());
			WriteLine(errF, "Total video memory (MB): " + bbStr((TotalVidMem() >> 10) >> 10));
			WriteLine(errF, "Available video memory (MB): " + bbStr((AvailVidMem() >> 10) >> 10));
			{ // GlobalMemoryStatus gets the fields of m as its memory block
				int bbBlock = CreateBank(32);
				PokeInt(bbBlock, 0, m->dwLength);
				PokeInt(bbBlock, 4, m->dwMemoryLoad);
				PokeInt(bbBlock, 8, m->dwTotalPhys);
				PokeInt(bbBlock, 12, m->dwAvailPhys);
				PokeInt(bbBlock, 16, m->dwTotalPageFile);
				PokeInt(bbBlock, 20, m->dwAvailPageFile);
				PokeInt(bbBlock, 24, m->dwTotalVirtual);
				PokeInt(bbBlock, 28, m->dwAvailVirtual);
				GlobalMemoryStatus(bbBlock);
				m->dwLength = PeekInt(bbBlock, 0);
				m->dwMemoryLoad = PeekInt(bbBlock, 4);
				m->dwTotalPhys = PeekInt(bbBlock, 8);
				m->dwAvailPhys = PeekInt(bbBlock, 12);
				m->dwTotalPageFile = PeekInt(bbBlock, 16);
				m->dwAvailPageFile = PeekInt(bbBlock, 20);
				m->dwTotalVirtual = PeekInt(bbBlock, 24);
				m->dwAvailVirtual = PeekInt(bbBlock, 28);
				FreeBank(bbBlock);
			}
			WriteLine(errF, "Global memory status: " + bbStr((m->dwAvailPhys >> 10) >> 10) + " MB/" + bbStr((m->dwTotalPhys >> 10) >> 10) + " MB (" + bbStr(m->dwAvailPhys >> 10) + " KB/" + bbStr(m->dwTotalPhys >> 10) + " KB)");
			WriteLine(errF, "Triangles rendered: " + bbStr(CurrTrisAmount));
			WriteLine(errF, "Active textures: " + bbStr(ActiveTextures()));
			WriteLine(errF, "");
			WriteLine(errF, "Error(s):");
		} else {
			canwriteError = 1;
			errF = OpenFile(ErrorFile);
			while (!Eof(errF)) {
				std::string l = ReadLine(errF);
				if (Left(l, Len(location)) == location) {
					canwriteError = 0;
					break;
				}
			}
			if (canwriteError) {
				SeekFile(errF, FileSize(ErrorFile));
			}
		}
		if (canwriteError) {
			WriteLine(errF, location + " ***************");
			while (Len(errStr) > 0) {
				WriteLine(errF, errStr);
				DebugLog(errStr);
				errStr = bbErrorLog();
			}
		}
		Msg = "Blitz3D Error! Details in " + Chr(34) + ErrorFile + Chr(34);
		MsgTimer = 1400.0f;
		CloseFile(errF);
	}
}
