{
	if (mNoLock)
		return;

	                                                                
	
	LPDIRECTDRAWSURFACE aSurface = GetSurface();

	if (!LockSurface())
		return;
				
	if (mLockedSurfaceDesc.ddpfPixelFormat.dwRGBBitCount == 16)
	{
		ushort* aDestPixelsRow = ((ushort*) mLockedSurfaceDesc.lpSurface) + (theY * mLockedSurfaceDesc.lPitch/2) + theX;		
		SRC_TYPE* aSrcPixelsRow = aSrcBits + 
			(theSrcRect.mY * theImage->mWidth) + theSrcRect.mX;				

		Pixel32 aRMask = mLockedSurfaceDesc.ddpfPixelFormat.dwRBitMask;
		Pixel32 aGMask = mLockedSurfaceDesc.ddpfPixelFormat.dwGBitMask;
		Pixel32 aBMask = mLockedSurfaceDesc.ddpfPixelFormat.dwBBitMask;

		Pixel32 aRRoundAdd = aRMask >> 1;
		Pixel32 aGRoundAdd = aGMask >> 1;
		Pixel32 aBRoundAdd = aBMask >> 1;

#ifdef OPTIMIZE_SOFTWARE_DRAWING
		bool performNormalBlit = true;
		if (gOptimizeSoftwareDrawing)                                          
		{
			if (aGMask == 0x7E0)
			{
				performNormalBlit = false;
				for (int y = 0; y < theSrcRect.mHeight; y++)
				{
					ushort* aDestPixels = aDestPixelsRow;
					SRC_TYPE* aSrcPixels = aSrcPixelsRow;					

					for (int x = 0; x < theSrcRect.mWidth; x++)
					{
						Pixel32 src = NEXT_SRC_COLOR;
						Pixel32 dest = *aDestPixels;

						int a = src >> 27;
						                    

						src = ((src & 0xFC00) << 11) + ((src >> 8) & 0xF800) + ((src >> 3) & 0x1F);
						dest = (dest | (dest << 16)) & 0x7E0F81F;
						dest += ((src - dest) * a) >> 5;
						dest &= 0x7E0F81F;
						*(aDestPixels++) = dest | (dest >> 16);
							                                                                                                       
							                                                                                                              
							                                                                                                              
					}				
					
					aDestPixelsRow += mLockedSurfaceDesc.lPitch/2;
					aSrcPixelsRow += theImage->mWidth;					
				}
			}
			else if (aGMask == 0x3E0)
			{
				performNormalBlit = false;
				for (int y = 0; y < theSrcRect.mHeight; y++)
				{
					ushort* aDestPixels = aDestPixelsRow;
					SRC_TYPE* aSrcPixels = aSrcPixelsRow;					

					for (int x = 0; x < theSrcRect.mWidth; x++)
					{
						Pixel32 src = NEXT_SRC_COLOR;
						Pixel32 dest = *aDestPixels;

						int a = src >> 27;
						                    

						src = ((src & 0xF800) << 10) + ((src >> 9) & 0x7C00) + ((src >> 3) & 0x1F);
						dest = (dest | (dest << 16)) & 0x3E07C1F;
						dest += ((src - dest) * a) >> 5;		                                 
						dest &= 0x3E07C1F;
						*(aDestPixels++) = dest | (dest >> 16);
							                                                                                                       
							                                                                                                              
							                                                                                                              
					}				
					
					
					aDestPixelsRow += mLockedSurfaceDesc.lPitch/2;
					aSrcPixelsRow += theImage->mWidth;					
				}
			}
		}
		if (performNormalBlit)
#endif
		{	
			for (int y = 0; y < theSrcRect.mHeight; y++)
			{
				ushort* aDestPixels = aDestPixelsRow;
				SRC_TYPE* aSrcPixels = aSrcPixelsRow;					

				for (int x = 0; x < theSrcRect.mWidth; x++)
				{
					Pixel32 src = NEXT_SRC_COLOR;
					Pixel32 dest = *aDestPixels;

					int a = src >> 24;
					int oma = 256 - a;
					
					*(aDestPixels++) = 
						(((((dest & aBMask) * oma) + (((src & 0x000000FF) * a * aBMask) >> 8) + aBRoundAdd) >> 8) & aBMask) +
						(((((dest & aGMask) * oma) + ((((src & 0x0000FF00) >> 8) * a * aGMask) >> 8) + aGRoundAdd) >> 8) & aGMask) +
						(((((dest & aRMask) * oma) + ((((src & 0x00FF0000) >> 16) * a * aRMask) >> 8) + aRRoundAdd) >> 8) & aRMask);
				}				
				
				aDestPixelsRow += mLockedSurfaceDesc.lPitch/2;
				aSrcPixelsRow += theImage->mWidth;					
			}
		}
	}
	else if (mLockedSurfaceDesc.ddpfPixelFormat.dwRGBBitCount == 32)
	{
		Pixel32* aDestPixelsRow = ((Pixel32*) mLockedSurfaceDesc.lpSurface) + (theY * mLockedSurfaceDesc.lPitch/4) + theX;		
		SRC_TYPE* aSrcPixelsRow = aSrcBits + 
			(theSrcRect.mY * theImage->mWidth) + theSrcRect.mX;				

		Pixel32 aRMask = mLockedSurfaceDesc.ddpfPixelFormat.dwRBitMask;
		Pixel32 aGMask = mLockedSurfaceDesc.ddpfPixelFormat.dwGBitMask;
		Pixel32 aBMask = mLockedSurfaceDesc.ddpfPixelFormat.dwBBitMask;

		Pixel32 aRRoundAdd = aRMask >> 1;
		Pixel32 aGRoundAdd = aGMask >> 1;
		Pixel32 aBRoundAdd = aBMask >> 1;

#ifdef OPTIMIZE_SOFTWARE_DRAWING
		if (gOptimizeSoftwareDrawing)
		{
			for (int y = 0; y < theSrcRect.mHeight; y++)
			{
				Pixel32* aDestPixels = aDestPixelsRow;
				SRC_TYPE* aSrcPixels = aSrcPixelsRow;					

				for (int x = 0; x < theSrcRect.mWidth; x++)
				{
					Pixel32 src = NEXT_SRC_COLOR;
					Pixel32 dest = *aDestPixels;

					int a = src >> 24;
					                    
					Pixel32 srctmp = src & 0xFF00FF;
					Pixel32 desttmp = dest & 0xFF00FF;
					desttmp = (desttmp + (((srctmp - desttmp) * a) >> 8)) & 0xFF00FF;
					src &= 0x00FF00;
					dest &= 0x00FF00;
					dest = (dest + (((src - dest) * a) >> 8)) & 0x00FF00;
					
					*(aDestPixels++) = dest | desttmp;
						                                                                                                         
						                                                                                                                
						                                                                                                                
				}				
				
				aDestPixelsRow += mLockedSurfaceDesc.lPitch/4;
				aSrcPixelsRow += theImage->mWidth;					
			}
		}
		else
#endif
		{
			for (int y = 0; y < theSrcRect.mHeight; y++)
			{
				Pixel32* aDestPixels = aDestPixelsRow;
				SRC_TYPE* aSrcPixels = aSrcPixelsRow;					

				for (int x = 0; x < theSrcRect.mWidth; x++)
				{
					Pixel32 src = NEXT_SRC_COLOR;
					Pixel32 dest = *aDestPixels;

					int a = src >> 24;
					int oma = 256 - a;
					
					*(aDestPixels++) = 
						(((((dest & aBMask) * oma) + ((((src & 0x000000FF) * a) >> 8) * aBMask) + aBRoundAdd) >> 8) & aBMask) +
						(((((dest & aGMask) * oma) + (((((src & 0x0000FF00) >> 8) * a) >> 8) * aGMask) + aGRoundAdd) >> 8) & aGMask) +
						(((((dest & aRMask) * oma) + (((((src & 0x00FF0000) >> 16) * a) >> 8) * aRMask) + aRRoundAdd) >> 8) & aRMask);
				}				
				
				aDestPixelsRow += mLockedSurfaceDesc.lPitch/4;
				aSrcPixelsRow += theImage->mWidth;					
			}
		}
	}

	UnlockSurface();
}