struct Command_Structure
{
	__int32 Command_Number;

	__int32 Tick_Number;

	float Angles[3];

	float Move[3];

	__int32 Buttons;

	__int8 Additional_Bytes_1[8];

	__int32 Random_Seed;

	__int8 Additional_Bytes_2[6];

	__int8 Typing;

	__int8 Additional_Bytes_3[7];

	__int8 Context;

	__int8 Additional_Bytes_4[1];

	float Forward[3];

	__int8 Additional_Bytes_5[240];
};

Redirection_Manager::Manager_Structure Copy_Command_Manager;

void Copy_Command(void* Unknown_Parameter, Command_Structure* Command, void* Stack)
{
	void* Local_Player = Get_Local_Player();

	if (*(__int8*)((unsigned __int64)Local_Player + 215) == 0)
	{
		__int8 Move_Type = *(__int8*)((unsigned __int64)Local_Player + 508);

		auto Angle_Vectors = [](float* Angles, float* Forward, float* Right, float* Up) -> void
		{
			using Angle_Vectors_Type = void(*)(float* Angles, float* Forward, float* Right, float* Up);

			static void* Angle_Vectors = Byte_Manager::Find_Bytes(16235455, (unsigned __int8*)Client_Module, 13604689161566428982ull);

			Angle_Vectors_Type((unsigned __int64)Angle_Vectors)(Angles, Forward, Right, Up);
		};

		float Move_Angles[3] = { Command->Angles[0], Command->Angles[1] };

		static float Previous_Move_Angle_Y;

		float* Velocity = (float*)((unsigned __int64)Local_Player + 336);

		if ((Command->Buttons & 2) + Move_Type == 4)
		{
			Command->Move[0] = 0.f;

			if (*(__int32*)((unsigned __int64)Local_Player + 780) == -1)
			{
				Command->Buttons &= ~2;
			}
			else
			{
				Command->Buttons &= ~(*(__int32*)((unsigned __int64)Local_Player + 11356) & 2);
			}

			if ((Command->Buttons & 262144) == 262144)
			{
				Command->Buttons |= 4;

				if (__builtin_signbitf(Velocity[2]) == 1)
				{
					Command->Buttons &= ~4;
				}
			}

			float Difference = __builtin_remainderf(Move_Angles[1] - Previous_Move_Angle_Y, 360.f);

			Previous_Move_Angle_Y = Move_Angles[1];

			if (__builtin_fabsf(Difference) < __builtin_atan2f(30.f, __builtin_hypotf(Velocity[0], Velocity[1])) * 180.f / 3.1415927f)
			{
				float Strafe_Angle = __builtin_remainderf(Move_Angles[1] - __builtin_atan2f(Velocity[1], Velocity[0]) * 180.f / 3.1415927f, 360.f);

				if (__builtin_signbitf(Strafe_Angle) == 0)
				{
					Command->Move[1] = -10000.f;
				}
				else
				{
					Command->Move[1] = 10000.f;
				}

				Move_Angles[1] -= Strafe_Angle;
			}
			else
			{
				if (__builtin_signbitf(Difference) == 0)
				{
					Command->Move[1] = -10000.f;
				}
				else
				{
					Command->Move[1] = 10000.f;
				}
			}
		}
		else
		{
			Previous_Move_Angle_Y = Move_Angles[1];
		}

		float Desired_Move[3];

		float Desired_Move_Forward[3];

		float Desired_Move_Right[3];

		Angle_Vectors(Move_Angles, Desired_Move_Forward, Desired_Move_Right, nullptr);

		auto Vector_Normalize = [](float* Vector) -> float
		{
			using Vector_Normalize_Type = float(*)(float* Vector);

			static void* Vector_Normalize = Byte_Manager::Find_Bytes(495, (unsigned __int8*)Client_Module, 18020419034984324545ull);

			return Vector_Normalize_Type((unsigned __int64)Vector_Normalize)(Vector);
		};

		auto Get_Ladder_Move = [&](float* Move, float* Forward, float Forward_Move, float* Right, float Side_Move, float* Ladder_Normal) -> void
		{
			Move[0] = Forward[0] * Forward_Move + Right[0] * Side_Move;

			Move[1] = Forward[1] * Forward_Move + Right[1] * Side_Move;

			float Normal_Move = Move[0] * Ladder_Normal[0] + Move[1] * Ladder_Normal[1];

			Move[0] -= Ladder_Normal[0] * Normal_Move;

			Move[1] -= Ladder_Normal[1] * Normal_Move;

			float Cross[3] =
			{
				-Ladder_Normal[1],

				Ladder_Normal[0]
			};

			Vector_Normalize(Cross);

			Move[2] = (Forward[2] * Forward_Move + Right[2] * Side_Move) - (Ladder_Normal[0] * Cross[1] - Ladder_Normal[1] * Cross[0]) * Normal_Move;
		};

		float* Ladder_Normal = (float*)((unsigned __int64)Local_Player + 11560);

		if (Move_Type == 2)
		{
			Desired_Move_Forward[2] = 0.f;

			Vector_Normalize(Desired_Move_Forward);

			Desired_Move_Right[2] = 0.f;

			Vector_Normalize(Desired_Move_Right);

			Desired_Move[0] = Desired_Move_Forward[0] * Command->Move[0] + Desired_Move_Right[0] * Command->Move[1];

			Desired_Move[1] = Desired_Move_Forward[1] * Command->Move[0] + Desired_Move_Right[1] * Command->Move[1];
		}
		else
		{
			Get_Ladder_Move(Desired_Move, Desired_Move_Forward, std::clamp(Command->Move[0], -200.f, 200.f), Desired_Move_Right, std::clamp(Command->Move[1], -200.f, 200.f), Ladder_Normal);
		}

		auto Correct_Movement = [&](float* Angles, __int32 Move_Type, float* Move, float* Desired_Move, float* Ladder_Normal, __int32* Buttons) -> void
		{
			float Move_Forward[3];

			float Move_Right[3];

			float Move_Up[3];

			Angle_Vectors(Angles, Move_Forward, Move_Right, Move_Up);

			if (Move_Type == 2)
			{
				Move_Forward[2] = 0.f;

				Vector_Normalize(Move_Forward);

				Move_Right[2] = 0.f;

				Vector_Normalize(Move_Right);

				float Divisor = Move_Forward[0] * Move_Right[1] - Move_Right[0] * Move_Forward[1];

				Move[0] = std::clamp((Desired_Move[0] * Move_Right[1] - Move_Right[0] * Desired_Move[1]) / Divisor, -10000.f, 10000.f);

				Move[1] = std::clamp((Move_Forward[0] * Desired_Move[1] - Desired_Move[0] * Move_Forward[1]) / Divisor, -10000.f, 10000.f);
			}
			else
			{
				float Ladder_Move[3][3];

				Get_Ladder_Move(Ladder_Move[0], Move_Forward, 1.f, Move_Forward, 0.f, Ladder_Normal);

				Get_Ladder_Move(Ladder_Move[1], Move_Right, 1.f, Move_Right, 0.f, Ladder_Normal);

				Get_Ladder_Move(Ladder_Move[2], Move_Up, 1.f, Move_Up, 0.f, Ladder_Normal);

				static float Solutions[9][3] =
				{
					{ -200.f },

					{ 0.f, -200.f },

					{ },

					{ 200.f },

					{ 0.f, 200.f },

					{ -200.f, -200.f },

					{ -200.f, 200.f },

					{ 200.f, -200.f },

					{ 200.f, 200.f }
				};

				__int8 Solution_Number = 0;

				float Least_Deviation = __builtin_inff();

				__int8 Solution;

				Traverse_Solutions_Label:
				{
					Ladder_Move[0][0] = (Ladder_Move[0][0] * Solutions[Solution_Number][0]) - Desired_Move[0];

					Ladder_Move[0][1] = (Ladder_Move[0][1] * Solutions[Solution_Number][0]) - Desired_Move[1];

					Ladder_Move[0][2] = (Ladder_Move[0][2] * Solutions[Solution_Number][0]) - Desired_Move[2];

					Ladder_Move[1][0] = Ladder_Move[1][0] * Solutions[Solution_Number][1];

					Ladder_Move[1][1] = Ladder_Move[1][1] * Solutions[Solution_Number][1];

					Ladder_Move[1][2] = Ladder_Move[1][2] * Solutions[Solution_Number][1];

					Ladder_Move[2][0] = Ladder_Move[2][0] * Solutions[Solution_Number][1];

					Ladder_Move[2][1] = Ladder_Move[2][1] * Solutions[Solution_Number][1];

					Ladder_Move[2][2] = Ladder_Move[2][2] * Solutions[Solution_Number][1];

					auto Calculate_Deviation = [&](float Rotation) -> float
					{
						float Side[2] = { __builtin_cosf(Rotation), __builtin_sinf(Rotation) };

						float Deviation[3] =
						{
							Ladder_Move[0][0] + (Ladder_Move[1][0] * Side[0] - Ladder_Move[2][0] * Side[1]),

							Ladder_Move[0][1] + (Ladder_Move[1][1] * Side[0] - Ladder_Move[2][1] * Side[1]),

							Ladder_Move[0][2] + (Ladder_Move[1][2] * Side[0] - Ladder_Move[2][2] * Side[1])
						};

						return __builtin_fabsf(Deviation[0]) + __builtin_fabsf(Deviation[1]) + __builtin_fabsf(Deviation[2]);
					};

					float Rotations[3] = { 0.f, 0.141808f };

					float Deviations[3] = { Calculate_Deviation(Rotations[0]) };

					if (Solutions[Solution_Number][1] != 0.f)
					{
						Deviations[1] = Calculate_Deviation(Rotations[1]);

						Approximate_Rotation_Label:
						{
							if (Deviations[0] > Deviations[1])
							{
								std::swap(Deviations[0], Deviations[1]);

								std::swap(Rotations[0], Rotations[1]);
							}

							Rotations[2] = Rotations[0] + (Rotations[0] - Rotations[1]);

							Deviations[2] = Calculate_Deviation(Rotations[2]);

							if (Deviations[0] > Deviations[2])
							{
								Rotations[1] = Rotations[0] + (Rotations[0] - Rotations[1]) * 0.875f;

								Deviations[1] = Calculate_Deviation(Rotations[1]);

								Rotations[1] = Rotations[2 - (Deviations[1] < Deviations[2])];

								Deviations[1] = Deviations[2 - (Deviations[1] < Deviations[2])];
							}
							else
							{
								Rotations[1] = Rotations[0] - (Rotations[0] - Rotations[1]) * 0.125f;

								Deviations[1] = Calculate_Deviation(Rotations[1]);
							}

							if (Deviations[0] != Deviations[1])
							{
								goto Approximate_Rotation_Label;
							}
						}
					}

					if (Deviations[0] < Least_Deviation)
					{
						Least_Deviation = Deviations[0];

						Solutions[Solution_Number][2] = Rotations[0] * 180.f / 3.1415927f;

						Solution = Solution_Number;
					}

					Solution_Number += 1;

					if (Solution_Number != sizeof(Solutions) / sizeof(Solutions[0]))
					{
						goto Traverse_Solutions_Label;
					}
				}

				Move[0] = Solutions[Solution][0];

				Move[1] = Solutions[Solution][1];

				Angles[2] = Solutions[Solution][2];
			}

			*Buttons &= ~1560;

			if (__builtin_truncf(Move[0]) != 0.f)
			{
				*Buttons |= 8 * (__builtin_signbitf(Move[0]) + 1);
			}

			if (__builtin_truncf(Move[1]) != 0.f)
			{
				*Buttons |= 512 * ((__builtin_signbitf(Move[1]) ^ 1) + 1);
			}
		};

		Correct_Movement(Command->Angles, Move_Type, Command->Move, Desired_Move, Ladder_Normal, &Command->Buttons);

		Command->Typing = 0;

		Bullets_Fired = 0;

		__int32 Previous_Buttons = Command->Buttons;

		Command->Buttons |= 1;

		static void* Prediction = Byte_Manager::Solve_Relative(Byte_Manager::Find_Bytes(136537483800711, (unsigned __int8*)Client_Module, 5560394368363882641), 3);

		*(__int16*)((unsigned __int64)Prediction + 12) = 1;

		auto Suppress_Events = [](__int8 State) -> void
		{
			static void* Prediction_System_Reference = Byte_Manager::Solve_Relative(Byte_Manager::Find_Bytes(903, (unsigned __int8*)Client_Module, 16784221226330041059ull), 3);

			void* Prediction_System = *(void**)Prediction_System_Reference;

			Traverse_Events_Label:
			{
				*(__int8*)((unsigned __int64)Prediction_System + 16) = State;

				Prediction_System = *(void**)((unsigned __int64)Prediction_System + 8);

				if (Prediction_System != nullptr)
				{
					goto Traverse_Events_Label;
				}
			}
		};

		Suppress_Events(1);

		float Local_Previous_Origin[3];

		float* Local_Origin = (float*)((unsigned __int64)Local_Player + 1080);

		Byte_Manager::Copy_Bytes(1, Local_Previous_Origin, sizeof(Local_Previous_Origin), Local_Origin);

		static void* Move_Helper = Byte_Manager::Solve_Relative(Byte_Manager::Find_Bytes(28807, (unsigned __int8*)Client_Module, 2332256697955850039), 3);

		Redirected_Run_Command(Prediction, Local_Player, Command, Move_Helper);

		Suppress_Events(0);

		*(__int8*)((unsigned __int64)Prediction + 12) = 0;

		Command->Buttons = Previous_Buttons;

		__int8 Send_Packet = 0;

		__int32 Choked_Commands = Get_Choked_Commands();

		if (Choked_Commands >= Interface_Minimum_Choked_Commands.Integer)
		{
			if (Choked_Commands >= Interface_Maximum_Choked_Commands.Integer)
			{
				goto Send_Packet_Label;
			}

			static float Local_Networked_Origin[3];

			if (__builtin_fabsf(Local_Networked_Origin[0] - Local_Origin[0]) + __builtin_fabsf(Local_Networked_Origin[1] - Local_Origin[1]) + __builtin_fabsf(Local_Networked_Origin[2] - Local_Origin[2]) > 64.f)
			{
				Send_Packet_Label:
				{
					Byte_Manager::Copy_Bytes(1, Local_Networked_Origin, sizeof(Local_Networked_Origin), Local_Origin);

					Send_Packet = 1;
				}
			}
		}

		__int32 Entity_Number = 1;

		static void* Entity_List = (void*)((unsigned __int64)Byte_Manager::Solve_Relative(Byte_Manager::Find_Bytes(127111, (unsigned __int8*)Client_Module, 13429843744974553245ull), 3) + 8);

		using Get_Latency_Type = float(**)(void* Network_Channel, __int32 Type);

		void* Network_Channel = Get_Network_Channel();

		float Latency = (*Get_Latency_Type(*(unsigned __int64*)Network_Channel + 72))(Network_Channel, 0);

		using Get_Interpolation_Time_Type = float(*)();

		static void* Get_Interpolation_Time = Byte_Manager::Find_Bytes(489591, (unsigned __int8*)Engine_Module, 2757148467592335056);

		float Interpolation_Time = Get_Interpolation_Time_Type((unsigned __int64)Get_Interpolation_Time)();

		float Corrected_Latency = std::clamp(Latency + Interpolation_Time, 0.f, 1.f);

		Global_Variables_Structure* Global_Variables = Get_Global_Variables();

		struct Target_Structure
		{
			__int32 Priority;

			void* Self;

			__int32 Tick_Number;

			__int8 Valid;

			float Distance;
		};

		static std::vector<Target_Structure> Sorted_Target_List;

		Sorted_Target_List.clear();

		Traverse_Entity_List_Label:
		{
			Player_Data_Structure* Player_Data = &Players_Data[Entity_Number];

			if (Player_Data->Priority != -1)
			{
				void* Entity = *(void**)((unsigned __int64)Entity_List + (Entity_Number << 5));

				if (Entity != nullptr)
				{
					if (Entity != Local_Player)
					{
						if (*(__int8*)((unsigned __int64)Entity + 215) == 0)
						{
							if (Interface_Aim_Team.Integer + (*(__int32*)((unsigned __int64)Entity + 228) != *(__int32*)((unsigned __int64)Local_Player + 228)) != 0)
							{
								if (*(__int8*)((unsigned __int64)Entity + 514) == 0)
								{
									if ((*(__int32*)((unsigned __int64)Entity + 1104) & 32768) == 0)
									{
										if (*(__int32*)((unsigned __int64)Entity + 11440) == -1)
										{
											double Entity_Time = *(double*)((unsigned __int64)Player_Data->Data + 176);

											float* Entity_Origin = (float*)((unsigned __int64)Entity + 1080);

											Target_Structure Target =
											{
												Player_Data->Priority == -2 ? 0 : Player_Data->Priority,

												Entity,

												(__int32)((Entity_Time + Interpolation_Time) / Global_Variables->Interval_Per_Tick + 0.5),

												__builtin_fabs(Corrected_Latency - (Global_Variables->Tick_Number * Global_Variables->Interval_Per_Tick + Latency - Entity_Time)) <= 0.2,

												__builtin_fabsf(Local_Origin[0] - Entity_Origin[0]) + __builtin_fabsf(Local_Origin[1] - Entity_Origin[1]) + __builtin_fabsf(Local_Origin[2] - Entity_Origin[2])
											};

											Target.Valid *= *(__int32*)((unsigned __int64)Entity + 256) == *(__int32*)((unsigned __int64)Player_Data->Data + 256);

											Sorted_Target_List.push_back(Target);
										}
									}
								}
							}
						}
					}
				}
			}

			if (Entity_Number != Global_Variables->Maximum_Clients)
			{
				Entity_Number += 1;

				goto Traverse_Entity_List_Label;
			}
		}

		auto Target_List_Sort = [](Target_Structure& X, Target_Structure& Y) -> __int8
		{
			if (X.Priority == Y.Priority)
			{
				return X.Distance < Y.Distance;
			}

			return X.Priority > Y.Priority;
		};

		std::sort(Sorted_Target_List.begin(), Sorted_Target_List.end(), Target_List_Sort);

		__int8 In_Attack = 0;

		if (Bullets_Fired == 0)
		{
			using Get_Weapon_Type = void*(__thiscall*)(void* Entity);

			static void* Get_Weapon = Byte_Manager::Find_Bytes(2157215077193497283, (unsigned __int8*)Client_Module, 16457719395962935568ull);

			void* Weapon = Get_Weapon_Type((unsigned __int64)Get_Weapon)(Local_Player);

			if (Weapon != nullptr)
			{
				Command->Buttons |= 8192 * (*(__int32*)((unsigned __int64)Weapon + 7240) == 0);
			}
		}
		else
		{
			if (__builtin_abs(*(__int32*)((unsigned __int64)Local_Player + 11584) - Shot_Tick_Number) * Global_Variables->Interval_Per_Tick > 0.5)
			{
				if ((Command->Buttons & 2048) == 0)
				{
					if (Choked_Commands != 0)
					{
						size_t Target_Number = 0;

						using Get_Eye_Position_Type = void(**)(void* Entity, float* Eye_Position);

						float Eye_Position[3];

						(*Get_Eye_Position_Type(*(unsigned __int64*)Local_Player + 1128))(Local_Player, Eye_Position);

						auto Compensate_Spread = [&]() -> void
						{
							float Spread[3] =
							{
								-0.041726142f * Weapon_Spread[0],

								-0.015735209f * Weapon_Spread[1],

								1.f
							};

							Vector_Normalize(Spread);

							float Length = 1.f - __builtin_powf(Spread[0], 2.f);

							float Rotation[2] =
							{
								max(1e-45f, __builtin_sqrtf(Length - __builtin_powf(Command->Forward[2], 2.f))),

								Command->Forward[2] - (Command->Forward[2] - __builtin_copysignf(__builtin_sqrtf(Length), Command->Forward[2])) * (Rotation[0] == 1e-45f)
							};

							float Angles[3] =
							{
								__builtin_atan2f(Spread[1] * Rotation[0] - Spread[2] * Rotation[1], Spread[1] * Rotation[1] + Spread[2] * Rotation[0]) * 180.f / 3.1415927f,

								__builtin_atan2f(Command->Forward[0] * Spread[0] + Command->Forward[1] * Rotation[0], Command->Forward[0] * Rotation[0] - Command->Forward[1] * Spread[0]) * 180.f / 3.1415927f
							};

							Angle_Vectors(Angles, Command->Forward, nullptr, nullptr);

							Command->Forward[0] = __builtin_truncf(Command->Forward[0] * 1000.f) / 1000.f;

							Command->Forward[1] = __builtin_truncf(Command->Forward[1] * 1000.f) / 1000.f;

							Command->Forward[2] = __builtin_truncf(Command->Forward[2] * 1000.f) / 1000.f;
						};

						Recent_Player_Data_Number = 0;

						Traverse_Sorted_Target_List_Label:
						{
							if (Target_Number != Sorted_Target_List.size())
							{
								Target_Structure* Target = &Sorted_Target_List.at(Target_Number);

								using Get_Studio_Header_Type = void*(*)(void* Entity);

								static void* Get_Studio_Header = Byte_Manager::Find_Bytes(528343263, (unsigned __int8*)Client_Module, 15539617736627983104ull);

								void* Studio_Header = Get_Studio_Header_Type((unsigned __int64)Get_Studio_Header)(Target->Self);

								void* Hitbox_Set = (void*)(*(unsigned __int64*)Studio_Header + *(__int32*)(*(unsigned __int64*)Studio_Header + 176) + 12 * *(__int32*)((unsigned __int64)Target->Self + 5848));

								auto Find_Hitbox_By_Group = [&](__int32 Group) -> void*
								{
									__int32 Hitbox_Number = 0;

									Traverse_Hitboxes_Label:
									{
										void* Hitbox = nullptr;

										if (Hitbox_Number != *(__int32*)((unsigned __int64)Hitbox_Set + 4))
										{
											Hitbox = (void*)((unsigned __int64)Hitbox_Set + *(__int32*)((unsigned __int64)Hitbox_Set + 8) + Hitbox_Number * 68);

											if (*(__int32*)((unsigned __int64)Hitbox + 4) != Group)
											{
												Hitbox_Number += 1;

												goto Traverse_Hitboxes_Label;
											}
										}

										return Hitbox;
									}
								};

								void* Hitbox = Find_Hitbox_By_Group(Interface_Aim_Group.Integer);

								if (Hitbox != nullptr)
								{
									Player_Data_Structure* Player_Data = &Players_Data[*(__int32*)((unsigned __int64)Target->Self + 136)];

									struct Frame_Data_Structure
									{
										__int8 Data[sizeof(Player_Data_Structure::Data)];

										std::vector<Player_Data_Structure::Modification_Structure> Modifications_Data;

										__int8 Animations_Data[sizeof(Player_Data_Structure::Animations_Data)];
									};

									static Frame_Data_Structure Frame_Data;

									Save_Player_Data(Frame_Data.Data, Target->Self, Frame_Data.Modifications_Data, Frame_Data.Animations_Data);

									struct Trace_Structure
									{
										__int8 Additional_Bytes_1[12];

										float End[3];

										float Normal[3];

										__int8 Additional_Bytes_2[8];

										float Fraction;

										__int8 Additional_Bytes_3[7];

										__int8 Solid;

										__int8 Additional_Bytes_4[24];

										__int32 Group;

										__int8 Additional_Bytes_5[4];

										void* Entity;

										__int8 Additional_Bytes_6[4];
									};

									if (Interface_Extrapolation.Integer == 1)
									{
										if ((Target->Valid ^ 1) + Player_Data->Teleported != 0)
										{
											__int32 Exponent = Player_Data->Tick_Number[1] - Player_Data->Tick_Number[0];

											if (Exponent > 0)
											{
												__int32 Extrapolation_Ticks = (__int32)(max(0, Global_Variables->Tick_Number - Player_Data->Tick_Number[1]) + Latency / Global_Variables->Interval_Per_Tick + 0.5) / Exponent * Exponent;

												if ((Extrapolation_Ticks - Exponent | (__int32)(1. / Global_Variables->Interval_Per_Tick + 0.5) - Extrapolation_Ticks) >= 0)
												{
													Target->Valid = 0;

													using Set_Ground_Entity_Type = void(*)(void* Entity, void* Ground_Entity);

													static void* Set_Ground_Entity = Byte_Manager::Find_Bytes(245231, (unsigned __int8*)Client_Module, 6146399131556111791);

													__int32 Flags = *(__int32*)((unsigned __int64)Target->Self + 1104);

													Set_Ground_Entity_Type((unsigned __int64)Set_Ground_Entity)(Target->Self, (Flags & 1) == 1 ? *(void**)Entity_List : nullptr);

													*(__int8*)((unsigned __int64)Target->Self + 10728) = (Flags & 2) == 2;

													using Perform_Trace_Type = void(**)(void* Movement, float* Start, float* End, __int32 Mask, __int32 Group, Trace_Structure* Trace);

													static void* Movement = Byte_Manager::Solve_Relative(Byte_Manager::Find_Bytes(31394695, (unsigned __int8*)Client_Module, 17805682010550749776ull), 3);

													*(void**)((unsigned __int64)Movement + 8) = Target->Self;

													*(__int32*)(*(unsigned __int64*)((unsigned __int64)Movement + 16) + 4) = *(__int32*)((unsigned __int64)Target->Self + 256);

													float* Target_Origin = (float*)((unsigned __int64)Target->Self + 1080);

													Trace_Structure Trace;

													(*Perform_Trace_Type(*(unsigned __int64*)Movement + 88))(Movement, Target_Origin, Target_Origin, 33636363, 8, &Trace);

													if (Trace.Fraction == 0.f)
													{
														float Directions[12][3] =
														{
															{ Target_Origin[0] - 1.f, Target_Origin[1] - 1.f, Target_Origin[2] + 1.f },

															{ Target_Origin[0] + 1.f, Target_Origin[1] - 1.f, Target_Origin[2] + 1.f },

															{ Target_Origin[0] - 1.f, Target_Origin[1] + 1.f, Target_Origin[2] + 1.f },

															{ Target_Origin[0] + 1.f, Target_Origin[1] + 1.f, Target_Origin[2] + 1.f },

															{ Target_Origin[0] - 1.f, Target_Origin[1] - 1.f, Target_Origin[2] },

															{ Target_Origin[0] + 1.f, Target_Origin[1] - 1.f, Target_Origin[2] },

															{ Target_Origin[0] - 1.f, Target_Origin[1] + 1.f, Target_Origin[2] },

															{ Target_Origin[0] + 1.f, Target_Origin[1] + 1.f, Target_Origin[2] },

															{ Target_Origin[0] - 1.f, Target_Origin[1] - 1.f, Target_Origin[2] - 1.f },

															{ Target_Origin[0] + 1.f, Target_Origin[1] - 1.f, Target_Origin[2] - 1.f },

															{ Target_Origin[0] - 1.f, Target_Origin[1] + 1.f, Target_Origin[2] - 1.f },

															{ Target_Origin[0] + 1.f, Target_Origin[1] + 1.f, Target_Origin[2] - 1.f }
														};

														__int8 Trace_Number = 0;

														Decollision_Perform_Trace_Label:
														{
															(*Perform_Trace_Type(*(unsigned __int64*)Movement + 88))(Movement, Directions[Trace_Number], Target_Origin, 33636363, 8, &Trace);

															if (Trace.Fraction == 0.f)
															{
																Trace_Number += 1;

																if (Trace_Number != sizeof(Directions) / sizeof(Directions[0]))
																{
																	goto Decollision_Perform_Trace_Label;
																}
															}
															else
															{
																using Set_Origin_Type = void(*)(void* Entity, float* Origin);

																static void* Set_Origin = Byte_Manager::Find_Bytes(129892351, (unsigned __int8*)Client_Module, 5578744413008397460);

																Byte_Manager::Copy_Bytes(1, Target_Origin, sizeof(Trace.End), Trace.End);

																Set_Origin_Type((unsigned __int64)Set_Origin + 13)(Target->Self, Target_Origin);
															}
														}
													}

													Command_Structure Target_Command = { };

													Target_Command.Buttons |= 4 * ((Flags & 2) == 2);

													*(__int32*)((unsigned __int64)Target->Self + 10752) = Target_Command.Buttons;

													*(float*)((unsigned __int64)Target->Self + 11256) = *(float*)((unsigned __int64)Target->Self + 11452);

													if (*(__int8*)((unsigned __int64)Target->Self + 508) == 9)
													{
														float Directions[8][3] =
														{
															{ Target_Origin[0] - 2.f, Target_Origin[1], Target_Origin[2] },

															{ Target_Origin[0], Target_Origin[1] - 2.f, Target_Origin[2] },

															{ Target_Origin[0] + 2.f, Target_Origin[1], Target_Origin[2] },

															{ Target_Origin[0], Target_Origin[1] + 2.f, Target_Origin[2] },

															{ Target_Origin[0] - 2.f, Target_Origin[1] - 2.f, Target_Origin[2] },

															{ Target_Origin[0] + 2.f, Target_Origin[1] - 2.f, Target_Origin[2] },

															{ Target_Origin[0] - 2.f, Target_Origin[1] + 2.f, Target_Origin[2] },

															{ Target_Origin[0] + 2.f, Target_Origin[1] + 2.f, Target_Origin[2] }
														};

														__int8 Trace_Number = 0;

														Ladder_Perform_Trace_Label:
														{
															(*Perform_Trace_Type(*(unsigned __int64*)Movement + 88))(Movement, Target_Origin, Directions[Trace_Number], 33636363, 8, &Trace);

															using On_Ladder_Type = __int8(**)(void* Movement, Trace_Structure* Trace);

															if ((*On_Ladder_Type(*(unsigned __int64*)Movement + 280))(Movement, &Trace) == 0)
															{
																Trace_Number += 1;

																if (Trace_Number != sizeof(Directions) / sizeof(Directions[0]))
																{
																	goto Ladder_Perform_Trace_Label;
																}
															}

															Byte_Manager::Copy_Bytes(1, (float*)((unsigned __int64)Target->Self + 11560), sizeof(Trace.Normal), Trace.Normal);
														}
													}

													Byte_Manager::Copy_Bytes(1, Target_Command.Angles, sizeof(float[2]), (float*)((unsigned __int64)Target->Self + 13774));

													*(__int16*)((unsigned __int64)Prediction + 12) = 1;

													Suppress_Events(1);

													Extrapolate_Target_Label:
													{
														Correct_Movement(Target_Command.Angles, *(__int8*)((unsigned __int64)Target->Self + 508), Target_Command.Move, (float*)((unsigned __int64)Target->Self + 336), (float*)((unsigned __int64)Target->Self + 11560), &Target_Command.Buttons);

														Redirected_Run_Command(Prediction, Target->Self, &Target_Command, Move_Helper);

														Update_Animation_Type = 1;

														Redirected_Update_Animation(Target->Self);

														Update_Animation_Type = 0;

														if (Extrapolation_Ticks != 0)
														{
															Extrapolation_Ticks -= 1;

															goto Extrapolate_Target_Label;
														}
													}

													Suppress_Events(0);

													*(__int8*)((unsigned __int64)Prediction + 12) = 0;
												}
											}
										}
									}

									auto Restore_Player_Data = [&](void* Data, std::vector<Player_Data_Structure::Modification_Structure> Modifications_Data, void* Animations_Data) -> void
									{
										size_t Field_Number = 0;

										Traverse_Fields_Label:
										{
											Minimal_Prediction_Field_Structure* Field = &Prediction_Fields.at(Field_Number);

											if (Field->Type == 13)
											{
												__int32 Handle_Offset = 0;

												Traverse_Handle_List_Label:
												{
													__int32 Handle = *(__int32*)((unsigned __int64)Data + Field->Offset + Handle_Offset);

													if (Handle == -1)
													{
														Byte_Manager::Copy_Bytes(1, (void*)((unsigned __int64)Target->Self + Field->Offset + Handle_Offset), 4, &Handle);
													}
													else
													{
														if (Handle >> 14 == *(__int32*)((unsigned __int64)Entity_List + 8 + ((Handle & 16383) << 5)))
														{
															Byte_Manager::Copy_Bytes(1, (void*)((unsigned __int64)Target->Self + Field->Offset + Handle_Offset), 4, &Handle);
														}
													}

													Handle_Offset += 4;

													if (Handle_Offset != Field->Size)
													{
														goto Traverse_Handle_List_Label;
													}
												}
											}
											else
											{
												Byte_Manager::Copy_Bytes(1, (void*)((unsigned __int64)Target->Self + Field->Offset), Field->Size, (void*)((unsigned __int64)Data + Field->Offset));
											}

											Field_Number += 1;

											if (Field_Number != Prediction_Fields.size())
											{
												goto Traverse_Fields_Label;
											}
										}

										size_t Modification_Number = 0;

										Traverse_Modifications_Label:
										{
											if (Modification_Number != Modifications_Data.size())
											{
												Player_Data_Structure::Modification_Structure* Modification = &Modifications_Data.at(Modification_Number);

												Modification_Number += 1;

												if (Modification->Type != 7)
												{
													if (Modification->Type == 6)
													{
														if (Modification->Integer != -1)
														{
															if (Modification->Integer >> 14 != *(__int32*)((unsigned __int64)Entity_List + 8 + ((Modification->Integer & 16383) << 5)))
															{
																goto Traverse_Modifications_Label;
															}
														}
													}

													Byte_Manager::Copy_Bytes(1, &((Player_Data_Structure::Modification_Structure*)(*(unsigned __int64*)(*(unsigned __int64*)((unsigned __int64)Target->Self + 5704) + 16) + 24))[Modification_Number - 1], sizeof(Player_Data_Structure::Modification_Structure), (void*)Modification);
												}

												goto Traverse_Modifications_Label;
											}
										}

										Byte_Manager::Copy_Bytes(1, *(void**)((unsigned __int64)Target->Self + 13736), sizeof(Player_Data_Structure::Animations_Data), Animations_Data);
									};

									if (Target->Valid == 1)
									{
										Restore_Player_Data(Player_Data->Data, Player_Data->Modifications_Data, Player_Data->Animations_Data);
									}

									Compute_Torso_Rotation(*(void**)((unsigned __int64)Target->Self + 13736), Studio_Header);

									using Invalidate_Cache_Type = void(*)(void* Entity);

									static void* Invalidate_Cache = Byte_Manager::Find_Bytes(963, (unsigned __int8*)Client_Module, 12943828360708440840ull);

									Invalidate_Cache_Type((unsigned __int64)Invalidate_Cache)(Target->Self);

									using Setup_Bones_Type = __int8(**)(void* Entity, void* Bones, __int32 Maximum_Bones, __int32 Mask, double Time);

									float Bones[128][3][4];

									if ((*Setup_Bones_Type(*(unsigned __int64*)((unsigned __int64)Target->Self + 8) + 128))((void*)((unsigned __int64)Target->Self + 8), Bones, sizeof(Bones) / sizeof(Bones[0]), 524032, Global_Variables->Time) == 1)
									{
										auto Perform_Trace = [&](float* Direction) -> __int8
										{
											struct alignas(16) Ray_Structure
											{
												__int8 Ray[65];

												void Initialize(float* Start, float* End)
												{
													Byte_Manager::Copy_Bytes(1, Ray, sizeof(float[3]), Start);

													Byte_Manager::Set_Bytes(1, (void*)((unsigned __int64)Ray + 12), sizeof(Ray) - 12, 0);

													float Delta[3] =
													{
														End[0] - Start[0],

														End[1] - Start[1],

														End[2] - Start[2]
													};

													Byte_Manager::Copy_Bytes(1, (float*)((unsigned __int64)Ray + 16), sizeof(Delta), Delta);

													*(__int8*)((unsigned __int64)Ray + 64) = 1;

													*(__int8*)((unsigned __int64)Ray + 65) = __builtin_fabsf(Delta[0]) + __builtin_fabsf(Delta[1]) + __builtin_fabsf(Delta[2]) != 0.f;
												}
											};

											struct Filter_Structure
											{
												void* Table;

												void* Skip;

												__int8 Additional_Bytes[16];
											};

											using Perform_Trace_Type = void(**)(void* Tracer, Ray_Structure* Ray, __int32 Mask, Filter_Structure* Filter, Trace_Structure* Trace);

											static void* Tracer = Byte_Manager::Solve_Relative(Byte_Manager::Find_Bytes(34351873927, (unsigned __int8*)Engine_Module, 5479928710108177271), 3);

											Ray_Structure Ray;

											Vector_Normalize(Direction);

											float End[3]
											{
												Eye_Position[0] + Direction[0] * Weapon_Range,

												Eye_Position[1] + Direction[1] * Weapon_Range,

												Eye_Position[2] + Direction[2] * Weapon_Range
											};

											Ray.Initialize(Eye_Position, End);

											static void* Filter_Table = Byte_Manager::Solve_Relative(Byte_Manager::Find_Bytes(1047431, (unsigned __int8*)Client_Module, 8162175928024734831), 3);

											Filter_Structure Filter = { Filter_Table, Local_Player };

											Trace_Structure Trace;

											(*Perform_Trace_Type(*(unsigned __int64*)Tracer + 32))(Tracer, &Ray, 1174421507, &Filter, &Trace);

											if (Trace.Solid == 0)
											{
												using Clip_Trace_Type = void(*)(float* Start, float* End, __int32 Mask, Filter_Structure* Filter, Trace_Structure* Trace);

												static void* Clip_Trace = Byte_Manager::Find_Bytes(8388079, (unsigned __int8*)Client_Module, 11372293567939513175ull);

												Clip_Trace_Type((unsigned __int64)Clip_Trace)(Eye_Position, End, 1174421507, &Filter, &Trace);
											}

											if (Trace.Entity == Target->Self)
											{
												if (Interface_Aim_Intersection.Integer == 0)
												{
													return Trace.Group == Interface_Aim_Group.Integer;
												}

												return 1;
											}

											return 0;
										};

										float* Hitbox_Minimum = (float*)((unsigned __int64)Hitbox + 8);

										float* Hitbox_Maximum = (float*)((unsigned __int64)Hitbox + 20);

										float Hitbox_Center[3]
										{
											(Hitbox_Minimum[0] + Hitbox_Maximum[0]) / 2.f,

											(Hitbox_Minimum[1] + Hitbox_Maximum[1]) / 2.f,

											(Hitbox_Minimum[2] + Hitbox_Maximum[2]) / 2.f
										};

										__int32 Bone = *(__int32*)Hitbox;

										float Hitbox_Z_Vertices[8]
										{
											Bones[Bone][2][0] * Hitbox_Minimum[0] + Bones[Bone][2][1] * Hitbox_Minimum[1] + Bones[Bone][2][2] * Hitbox_Minimum[2],

											Bones[Bone][2][0] * Hitbox_Maximum[0] + Bones[Bone][2][1] * Hitbox_Minimum[1] + Bones[Bone][2][2] * Hitbox_Minimum[2],

											Bones[Bone][2][0] * Hitbox_Minimum[0] + Bones[Bone][2][1] * Hitbox_Maximum[1] + Bones[Bone][2][2] * Hitbox_Minimum[2],

											Bones[Bone][2][0] * Hitbox_Minimum[0] + Bones[Bone][2][1] * Hitbox_Minimum[1] + Bones[Bone][2][2] * Hitbox_Maximum[2],

											Bones[Bone][2][0] * Hitbox_Maximum[0] + Bones[Bone][2][1] * Hitbox_Maximum[1] + Bones[Bone][2][2] * Hitbox_Minimum[2],

											Bones[Bone][2][0] * Hitbox_Maximum[0] + Bones[Bone][2][1] * Hitbox_Minimum[1] + Bones[Bone][2][2] * Hitbox_Maximum[2],

											Bones[Bone][2][0] * Hitbox_Minimum[0] + Bones[Bone][2][1] * Hitbox_Maximum[1] + Bones[Bone][2][2] * Hitbox_Maximum[2],

											Bones[Bone][2][0] * Hitbox_Maximum[0] + Bones[Bone][2][1] * Hitbox_Maximum[1] + Bones[Bone][2][2] * Hitbox_Maximum[2]
										};

										float* Hitbox_Z_Extremes[2];

										std::tie(Hitbox_Z_Extremes[0], Hitbox_Z_Extremes[1]) = std::minmax_element(Hitbox_Z_Vertices, &Hitbox_Z_Vertices[sizeof(Hitbox_Z_Vertices) / sizeof(Hitbox_Z_Vertices[0])]);

										float Target_Origin[3] =
										{
											Bones[Bone][0][0] * Hitbox_Center[0] + Bones[Bone][0][1] * Hitbox_Center[1] + Bones[Bone][0][2] * Hitbox_Center[2] + Bones[Bone][0][3],

											Bones[Bone][1][0] * Hitbox_Center[0] + Bones[Bone][1][1] * Hitbox_Center[1] + Bones[Bone][1][2] * Hitbox_Center[2] + Bones[Bone][1][3],

											*Hitbox_Z_Extremes[0] + (*Hitbox_Z_Extremes[1] - *Hitbox_Z_Extremes[0]) * Interface_Aim_Height.Floating_Point + Bones[Bone][2][3]
										};

										Command->Forward[0] = Target_Origin[0] - Eye_Position[0];

										Command->Forward[1] = Target_Origin[1] - Eye_Position[1];

										Command->Forward[2] = Target_Origin[2] - Eye_Position[2];

										Vector_Normalize(Command->Forward);

										Compensate_Spread();

										if (Perform_Trace(Command->Forward) == 1)
										{
											if (Target->Valid == 1)
											{
												Command->Tick_Number = Target->Tick_Number;
											}

											struct Message_Structure
											{
												__int8 Message[64];

												void Construct(char(*Data)[260])
												{
													Byte_Manager::Set_Bytes(1, Message, sizeof(Message), 0);

													static void* Table = Byte_Manager::Solve_Relative(Byte_Manager::Find_Bytes(63367, (unsigned __int8*)Engine_Module, 7225005330345103473), 3);

													*(void**)Message = Table;

													*(__int8*)((unsigned __int64)Message + 8) = 1;

													using Append_Type = __int32(*)(void* Buffer, void* Unknown_Parameter, void* Data);

													static void* Append = Byte_Manager::Solve_Relative(Byte_Manager::Find_Bytes(520161, (unsigned __int8*)Engine_Module, 17326976298467606783ull), 1);

													Append_Type((unsigned __int64)Append)((void*)((unsigned __int64)Message + 32), nullptr, Data);
												}
											};

											Message_Structure Message;

											Message.Construct((char[2][260]){ "cl_lagcompensation", { (char)('0' + Target->Valid) } });

											using Write_Message_Type = __int8(**)(void* Message, void* Buffer);

											(*Write_Message_Type(*(unsigned __int64*)&Message + 40))(&Message, (void*)((unsigned __int64)Network_Channel + 88));

											Command->Context = Command->Buttons |= 1;

											if (Interface_Bruteforce.Integer == 1)
											{
												if (Player_Data->Priority != -2)
												{
													Recent_Player_Data_Number = *(__int32*)((unsigned __int64)Target->Self + 136);

													if (Player_Data->Memory_Tolerance == 0)
													{
														if (Player_Data->Tolerance == 0)
														{
															Player_Data->Shots_Fired = (Player_Data->Shots_Fired + 1) % Bruteforce_Angles_Count;

															Player_Data->Switch_X ^= Player_Data->Shots_Fired == 0;

															Player_Data->Tolerance = Interface_Bruteforce_Tolerance.Integer;
														}
														else
														{
															Player_Data->Tolerance -= 1;
														}
													}
													else
													{
														Player_Data->Memory_Tolerance -= 1;
													}
												}
											}

											Restore_Player_Data(Frame_Data.Data, Frame_Data.Modifications_Data, Frame_Data.Animations_Data);

											goto Found_Target_Label;
										}
									}

									Restore_Player_Data(Frame_Data.Data, Frame_Data.Modifications_Data, Frame_Data.Animations_Data);
								}

								Target_Number += 1;

								goto Traverse_Sorted_Target_List_Label;

								Found_Target_Label:
								{

								}
							}
						}

						if ((Command->Buttons & 1) == 1)
						{
							Command->Random_Seed = 33;

							Command->Command_Number = -98069271;

							if (Command->Context == 0)
							{
								Angle_Vectors(Command->Angles, Command->Forward, nullptr, nullptr);

								Compensate_Spread();
							}

							Command->Context = In_Attack = Send_Packet = 1;

							Shot_Tick_Number = *(__int32*)((unsigned __int64)Local_Player + 11584);
						}
					}
				}
			}
		}

		Command->Buttons &= ~(In_Attack ^ 1);

		Command->Buttons &= ~2048;

		if (Sorted_Target_List.size() != 0)
		{
			Command->Angles[0] = Interface_Angle_X.Floating_Point;

			float* Target_Origin = (float*)((unsigned __int64)Sorted_Target_List.at(0).Self + 1080);

			float Direction[2] =
			{
				Target_Origin[0] - Local_Origin[0],

				Target_Origin[1] - Local_Origin[1]
			};

			if (Send_Packet == 0)
			{
				if ((Command->Command_Number % 2) == 0)
				{
					Command->Angles[1] = __builtin_atan2f(Direction[1], Direction[0]) * 180.f / 3.1415927f + Interface_First_Choked_Angle_Y.Floating_Point;
				}
				else
				{
					Command->Angles[1] = __builtin_atan2f(Direction[1], Direction[0]) * 180.f / 3.1415927f + Interface_Second_Choked_Angle_Y.Floating_Point;
				}
			}
			else
			{
				Command->Angles[1] = __builtin_atan2f(Direction[1], Direction[0]) * 180.f / 3.1415927f + Interface_Angle_Y.Floating_Point;
			}
		}

		Correct_Movement(Command->Angles, Move_Type, Command->Move, Desired_Move, Ladder_Normal, &Command->Buttons);

		if (Send_Packet == 0)
		{
			__int32 Sequence_Number = *(__int32*)((unsigned __int64)Network_Channel + 12) = Redirected_Send_Datagram(Network_Channel, nullptr);

			Sequences[Sequence_Number % 90] = Get_Last_Command_Number();
		}
		else
		{
			Byte_Manager::Copy_Bytes(1, Update_Animation_Angles, sizeof(Update_Animation_Angles), Command->Angles);
		}

		*(__int8*)((unsigned __int64)Stack + 328) = Send_Packet;
	}

	Copy_Command_Manager.Special_Call(Unknown_Parameter, Command);
}

__attribute__((naked)) void Redirected_Copy_Command()
{
	asm("movq %rsp, %r8");
	asm("jmp %P0" : : "i"(Copy_Command));
}