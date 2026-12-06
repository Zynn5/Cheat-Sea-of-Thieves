namespace WeaponsMath
{
	inline bool PerformLineTraceVisibility(FVector Start, FVector End)
	{
		AActor* IgnoreData[1]{};

		TArray<AActor*> IgnoreActors{};
		IgnoreActors.Data = IgnoreData;
		IgnoreActors.Max = 1;

		if (Cache::Pawn)
			IgnoreActors.Data[IgnoreActors.Count++] = Cache::Pawn;

		FHitResult OutHit{};
		bool bHit = UKismetSystemLibrary::LineTraceSingle_NEW/*DEPRECATED*/(Cache::World, Start, End, ECollisionChannel::ECC_WorldStatic/*ECC_GameTraceChannel15*/, 0, IgnoreActors, 0, OutHit, true);
		if (bHit & 1)
			return 0;

		return 1;
	}

	inline bool PerformLineTraceHit(FVector Start, FVector End, FHitResult& OutHit)
	{
		AActor* IgnoreData[1]{};

		TArray<AActor*> IgnoreActors{};
		IgnoreActors.Data = IgnoreData;
		IgnoreActors.Max = 1;

		if (Cache::Pawn)
			IgnoreActors.Data[IgnoreActors.Count++] = Cache::Pawn;

		bool bHit = UKismetSystemLibrary::LineTraceSingle_NEW(Cache::World, Start, End, ECollisionChannel::ECC_WorldStatic, 0, IgnoreActors, 0, OutHit, true);
		return bHit;
	}

	inline int FindAllVisiblePoints(const FVector& predictedPos, const FVector& cameraLocation, FVector* outPoints, int maxPoints, float targetScaleX = 20.0f)
	{
		constexpr float Z_STEP = 14.0f;
		constexpr int   Z_COUNT = 11;

		float zOffsets[Z_COUNT];
		zOffsets[0] = 0.0f;
		for (int n = 1, i = 1; i < Z_COUNT; ++n, i += 2)
		{
			zOffsets[i] = n * Z_STEP;
			if (i + 1 < Z_COUNT)
				zOffsets[i + 1] = -n * Z_STEP;
		}

		const float xyOffsets[] = { 0.0f, 7.5f, -7.5f, 12.5f, -12.5f };
		constexpr int XY_COUNT = 5;

		int count = 0;
		for (int zi = 0; zi < Z_COUNT && count < maxPoints; ++zi)
		{
			for (int xi = 0; xi < XY_COUNT && count < maxPoints; ++xi)
			{
				const FVector point(predictedPos.X + xyOffsets[xi], predictedPos.Y + xyOffsets[xi], predictedPos.Z + zOffsets[zi]);

				if (PerformLineTraceVisibility(cameraLocation, point))
					outPoints[count++] = point;
			}
		}

		return count;
	}
... 