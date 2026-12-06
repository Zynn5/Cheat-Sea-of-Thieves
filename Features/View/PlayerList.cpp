#include "PlayerList.h"
#include "Includes.h"

namespace Features
{
	PlayerList::PlayerList(): Xore::Module("PlayerList") {}

	bool PlayerList::CanExecute()
	{
		return IsPlaying() && Cache::World && cfg.View.playerList && GameTheard::Executable(Cache::GameState, Cache::World);
	}

	void PlayerList::Tick()
	{
		ImGui::Begin("PlayersList");

		if (Cache::GameState && Cache::GameState->CrewService && Cache::GameState->CrewService->Crews.Data)
		{
			auto crews = Cache::GameState->CrewService->Crews;

			for (int c = 0; c < crews.Count; c++)
			{
				auto& crew = crews[c];
				auto players = crew.Players;

				const char* shipType = "Unknown Ship";
				int maxCrewSize = crew.CrewSessionTemplate.MaxPlayers;

				
				if (maxCrewSize == 2) 
				{
					shipType = "Sloop";
				}
				else if (maxCrewSize == 3)
				{
					shipType = "Brigatine";
				}
				else if (maxCrewSize == 4)
				{
					shipType = "Galleon";
				}

				ImGui::Text(shipType);

				for (int p = 0; p < players.Count; p++)
				{
					auto& player = players[p];
					if (!player) continue;

					char buf[0x50];
					auto playerName = player->PlayerName;

					if (playerName.Count > 0)
					{
						player->PlayerName.multi(buf, 0x50);
					}
					else
					{
						strcpy_s(buf, sizeof(buf), "Unknown");
					}

					ImGui::Text(buf);
				}
			}
		}

		ImGui::End();
	}
}