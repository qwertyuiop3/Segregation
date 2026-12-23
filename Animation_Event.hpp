Redirection_Manager::Manager_Structure Animation_Event_Manager;

void Redirected_Animation_Event(void* Animation_State, __int32 Event)
{
	if (__builtin_return_address(0) == (void*)((unsigned __int64)Client_Module + 2017810))
	{
		if (Event == 3)
		{
			if (*(void**)((unsigned __int64)Animation_State + 72) != *(void**)((unsigned __int64)Client_Module + 6257816))
			{
				//td: extrapolate
			}

			return;
		}
	}

	Animation_Event_Manager.Special_Call(Animation_State, Event);
}