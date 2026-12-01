// AptUtils.h: the Apt path helpers the movie and screen code share. Both take an Apt target path of the form
// "_level<N>.<name>...".
#pragma once
#ifndef BFME2_APTUTILS_H
#define BFME2_APTUTILS_H

namespace AptUtils
{
const char *SkipLevelN(const char *path);		// the text after the "_level<N>." prefix (null for a null path)
int LevelIndexFromTarget(const char *path);		// N of the "_level<N>" prefix (-1 without one)
}

const char *bfmePathLeafAfterMarker(const char *path);		// 0x00412889: the text after the last '~' or '/' of a gadget path

#endif
