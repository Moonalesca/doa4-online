# Third-party notices

This port builds the third-party code listed first, and builds on the work credited after it. Where it comes
from, and which files were taken, is in `third_party/README.md`.

## Code in this repository

### GekkoNet (BSD 2-Clause)

Copyright (c) 2024-2026, Jamie Meyer. Upstream: https://github.com/HeatXD/GekkoNet. Used for the lockstep input
exchange of online play (without its ASIO adapter: the port's own transport carries the packets). Licence file:
`third_party/GekkoNet/LICENSE`, reproduced here.

```
BSD 2-Clause License

Copyright (c) 2024-2026, Jamie Meyer

Redistribution and use in source and binary forms, with or without
modification, are permitted provided that the following conditions are met:

1. Redistributions of source code must retain the above copyright notice, this
   list of conditions and the following disclaimer.

2. Redistributions in binary form must reproduce the above copyright notice,
   this list of conditions and the following disclaimer in the documentation
   and/or other materials provided with the distribution.

THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE
FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER
CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY,
OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
```

### zpp_bits (MIT), inside GekkoNet

Copyright (c) 2021 Eyal Z. Upstream: https://github.com/eyalz800/zpp_bits. GekkoNet serialises its packets with it;
the header is taken as GekkoNet ships it (`third_party/GekkoNet/thirdparty/zpp/`). Licence file:
`third_party/GekkoNet/thirdparty/zpp/LICENSE`, reproduced here.

```
MIT License

Copyright (c) 2021 Eyal Z

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
```

### miniupnpc (BSD 3-Clause)

Copyright (c) 2005-2025, Thomas Bernard. Upstream: https://github.com/miniupnp/miniupnp. Used to ask the router
to open the host's UDP port (UPnP). Licence file: `third_party/miniupnpc/LICENSE`, reproduced here.

```
BSD 3-Clause License

Copyright (c) 2005-2025, Thomas BERNARD
All rights reserved.

Redistribution and use in source and binary forms, with or without
modification, are permitted provided that the following conditions are met:

1. Redistributions of source code must retain the above copyright notice, this
   list of conditions and the following disclaimer.

2. Redistributions in binary form must reproduce the above copyright notice,
   this list of conditions and the following disclaimer in the documentation
   and/or other materials provided with the distribution.

3. Neither the name of the copyright holder nor the names of its
   contributors may be used to endorse or promote products derived from
   this software without specific prior written permission.

THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE
FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER
CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY,
OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
```

### Monocypher (CC0 or BSD 2-Clause, at the user's choice)

Copyright (c) 2017-2023, Loup Vaillant; (c) 2017-2019, Michael Savage; (c) 2017-2023, Fabio Scotoni. Upstream:
https://monocypher.org (version 4.0.2, `third_party/monocypher/VERSION.txt`). Used for the real-online request side's
handshake and frame macs (Ed25519, X25519, SHA-512, HMAC-SHA-512). Licence file: `third_party/monocypher/LICENCE.md`;
its first part is reproduced here, and the full CC-0 text follows it in that file.

```
Monocypher as a whole is dual-licensed.  Choose whichever licence you
want from the two licences listed below.

The first licence is a regular 2-clause BSD licence.  The second licence
is the CC-0 from Creative Commons. It is intended to release Monocypher
to the public domain.  The BSD licence serves as a fallback option.

See the individual files for specific information about who contributed
to what file during which years.  See below for special notes.

Licence 1 (2-clause BSD)
------------------------

Copyright (c) 2017-2023, Loup Vaillant
Copyright (c) 2017-2019, Michael Savage
Copyright (c) 2017-2023, Fabio Scotoni
All rights reserved.

Redistribution and use in source and binary forms, with or without
modification, are permitted provided that the following conditions are
met:

1. Redistributions of source code must retain the above copyright
   notice, this list of conditions and the following disclaimer.

2. Redistributions in binary form must reproduce the above copyright
   notice, this list of conditions and the following disclaimer in the
   documentation and/or other materials provided with the
   distribution.

THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
"AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT
HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
(INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
```

### miniz (MIT)

Copyright 2013-2014 RAD Game Tools and Valve Software; Copyright 2010-2014 Rich Geldreich and Tenacious Software LLC.
Upstream: https://github.com/richgel999/miniz (version 3.0.2). Used to unpack the DOA2U importer and the upscaler the game downloads.
Licence file: `third_party/miniz/LICENSE`, reproduced here.

```
Copyright 2013-2014 RAD Game Tools and Valve Software
Copyright 2010-2014 Rich Geldreich and Tenacious Software LLC

All Rights Reserved.

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in
all copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
THE SOFTWARE.
```

### SPIRV-Cross (Apache License 2.0)

Copyright 2014-2024 The Khronos Group Inc.; Copyright 2015-2021 Arm Limited; Copyright 2016-2021 The Brenwill
Workshop Ltd.; Copyright 2019-2021 Hans-Kristian Arntzen. Upstream: https://github.com/KhronosGroup/SPIRV-Cross
(tag `vulkan-sdk-1.4.370.0`, commit `9386697ee5848b5244ebd39009568822a9d915bb`, `third_party/spirv-cross/VERSION.txt`).
Used for build-time and runtime SPIR-V 1.0 to Metal Shading Language (MSL 2.2) translation in `doa4_native`. Licence
file: `third_party/spirv-cross/LICENSE`, reproduced here.

```
                                 Apache License
                           Version 2.0, January 2004
                        http://www.apache.org/licenses/

   TERMS AND CONDITIONS FOR USE, REPRODUCTION, AND DISTRIBUTION

   1. Definitions.

      "License" shall mean the terms and conditions for use, reproduction,
      and distribution as defined by Sections 1 through 9 of this document.

      "Licensor" shall mean the copyright owner or entity authorized by
      the copyright owner that is granting the License.

      "Legal Entity" shall mean the union of the acting entity and all
      other entities that control, are controlled by, or are under common
      control with that entity. For the purposes of this definition,
      "control" means (i) the power, direct or indirect, to cause the
      direction or management of such entity, whether by contract or
      otherwise, or (ii) ownership of fifty percent (50%) or more of the
      outstanding shares, or (iii) beneficial ownership of such entity.

      "You" (or "Your") shall mean an individual or Legal Entity
      exercising permissions granted by this License.

      "Source" form shall mean the preferred form for making modifications,
      including but not limited to software source code, documentation
      source, and configuration files.

      "Object" form shall mean any form resulting from mechanical
      transformation or translation of a Source form, including but
      not limited to compiled object code, generated documentation,
      and conversions to other media types.

      "Work" shall mean the work of authorship, whether in Source or
      Object form, made available under the License, as indicated by a
      copyright notice that is included in or attached to the work
      (an example is provided in the Appendix below).

      "Derivative Works" shall mean any work, whether in Source or Object
      form, that is based on (or derived from) the Work and for which the
      editorial revisions, annotations, elaborations, or other modifications
      represent, as a whole, an original work of authorship. For the purposes
      of this License, Derivative Works shall not include works that remain
      separable from, or merely link (or bind by name) to the interfaces of,
      the Work and Derivative Works thereof.

      "Contribution" shall mean any work of authorship, including
      the original version of the Work and any modifications or additions
      to that Work or Derivative Works thereof, that is intentionally
      submitted to Licensor for inclusion in the Work by the copyright owner
      or by an individual or Legal Entity authorized to submit on behalf of
      the copyright owner. For the purposes of this definition, "submitted"
      means any form of electronic, verbal, or written communication sent
      to the Licensor or its representatives, including but not limited to
      communication on electronic mailing lists, source code control systems,
      and issue tracking systems that are managed by, or on behalf of, the
      Licensor for the purpose of discussing and improving the Work, but
      excluding communication that is conspicuously marked or otherwise
      designated in writing by the copyright owner as "Not a Contribution."

      "Contributor" shall mean Licensor and any individual or Legal Entity
      on behalf of whom a Contribution has been received by Licensor and
      subsequently incorporated within the Work.

   2. Grant of Copyright License. Subject to the terms and conditions of
      this License, each Contributor hereby grants to You a perpetual,
      worldwide, non-exclusive, no-charge, royalty-free, irrevocable
      copyright license to reproduce, prepare Derivative Works of,
      publicly display, publicly perform, sublicense, and distribute the
      Work and such Derivative Works in Source or Object form.

   3. Grant of Patent License. Subject to the terms and conditions of
      this License, each Contributor hereby grants to You a perpetual,
      worldwide, non-exclusive, no-charge, royalty-free, irrevocable
      (except as stated in this section) patent license to make, have made,
      use, offer to sell, sell, import, and otherwise transfer the Work,
      where such license applies only to those patent claims licensable
      by such Contributor that are necessarily infringed by their
      Contribution(s) alone or by combination of their Contribution(s)
      with the Work to which such Contribution(s) was submitted. If You
      institute patent litigation against any entity (including a
      cross-claim or counterclaim in a lawsuit) alleging that the Work
      or a Contribution incorporated within the Work constitutes direct
      or contributory patent infringement, then any patent licenses
      granted to You under this License for that Work shall terminate
      as of the date such litigation is filed.

   4. Redistribution. You may reproduce and distribute copies of the
      Work or Derivative Works thereof in any medium, with or without
      modifications, and in Source or Object form, provided that You
      meet the following conditions:

      (a) You must give any other recipients of the Work or
          Derivative Works a copy of this License; and

      (b) You must cause any modified files to carry prominent notices
          stating that You changed the files; and

      (c) You must retain, in the Source form of any Derivative Works
          that You distribute, all copyright, patent, trademark, and
          attribution notices from the Source form of the Work,
          excluding those notices that do not pertain to any part of
          the Derivative Works; and

      (d) If the Work includes a "NOTICE" text file as part of its
          distribution, then any Derivative Works that You distribute must
          include a readable copy of the attribution notices contained
          within such NOTICE file, excluding those notices that do not
          pertain to any part of the Derivative Works, in at least one
          of the following places: within a NOTICE text file distributed
          as part of the Derivative Works; within the Source form or
          documentation, if provided along with the Derivative Works; or,
          within a display generated by the Derivative Works, if and
          wherever such third-party notices normally appear. The contents
          of the NOTICE file are for informational purposes only and
          do not modify the License. You may add Your own attribution
          notices within Derivative Works that You distribute, alongside
          or as an addendum to the NOTICE text from the Work, provided
          that such additional attribution notices cannot be construed
          as modifying the License.

      You may add Your own copyright statement to Your modifications and
      may provide additional or different license terms and conditions
      for use, reproduction, or distribution of Your modifications, or
      for any such Derivative Works as a whole, provided Your use,
      reproduction, and distribution of the Work otherwise complies with
      the conditions stated in this License.

   5. Submission of Contributions. Unless You explicitly state otherwise,
      any Contribution intentionally submitted for inclusion in the Work
      by You to the Licensor shall be under the terms and conditions of
      this License, without any additional terms or conditions.
      Notwithstanding the above, nothing herein shall supersede or modify
      the terms of any separate license agreement you may have executed
      with Licensor regarding such Contributions.

   6. Trademarks. This License does not grant permission to use the trade
      names, trademarks, service marks, or product names of the Licensor,
      except as required for reasonable and customary use in describing the
      origin of the Work and reproducing the content of the NOTICE file.

   7. Disclaimer of Warranty. Unless required by applicable law or
      agreed to in writing, Licensor provides the Work (and each
      Contributor provides its Contributions) on an "AS IS" BASIS,
      WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or
      implied, including, without limitation, any warranties or conditions
      of TITLE, NON-INFRINGEMENT, MERCHANTABILITY, or FITNESS FOR A
      PARTICULAR PURPOSE. You are solely responsible for determining the
      appropriateness of using or redistributing the Work and assume any
      risks associated with Your exercise of permissions under this License.

   8. Limitation of Liability. In no event and under no legal theory,
      whether in tort (including negligence), contract, or otherwise,
      unless required by applicable law (such as deliberate and grossly
      negligent acts) or agreed to in writing, shall any Contributor be
      liable to You for damages, including any direct, indirect, special,
      incidental, or consequential damages of any character arising as a
      result of this License or out of the use or inability to use the
      Work (including but not limited to damages for loss of goodwill,
      work stoppage, computer failure or malfunction, or any and all
      other commercial damages or losses), even if such Contributor
      has been advised of the possibility of such damages.

   9. Accepting Warranty or Additional Liability. While redistributing
      the Work or Derivative Works thereof, You may choose to offer,
      and charge a fee for, acceptance of support, warranty, indemnity,
      or other liability obligations and/or rights consistent with this
      License. However, in accepting such obligations, You may act only
      on Your own behalf and on Your sole responsibility, not on behalf
      of any other Contributor, and only if You agree to indemnify,
      defend, and hold each Contributor harmless for any liability
      incurred by, or claims asserted against, such Contributor by reason
      of your accepting any such warranty or additional liability.

   END OF TERMS AND CONDITIONS

   APPENDIX: How to apply the Apache License to your work.

      To apply the Apache License to your work, attach the following
      boilerplate notice, with the fields enclosed by brackets "[]"
      replaced with your own identifying information. (Don't include
      the brackets!)  The text should be enclosed in the appropriate
      comment syntax for the file format. We also recommend that a
      file or class name and description of purpose be included on the
      same "printed page" as the copyright notice for easier
      identification within third-party archives.

   Copyright [yyyy] [name of copyright owner]

   Licensed under the Apache License, Version 2.0 (the "License");
   you may not use this file except in compliance with the License.
   You may obtain a copy of the License at

       http://www.apache.org/licenses/LICENSE-2.0

   Unless required by applicable law or agreed to in writing, software
   distributed under the License is distributed on an "AS IS" BASIS,
   WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
   See the License for the specific language governing permissions and
   limitations under the License.
```

### libopus (BSD 3-Clause)

Copyright 2001-2023 Xiph.Org, Skype Limited, Octasic, Jean-Marc Valin, Timothy B. Terriberry, CSIRO, Gregory Maxwell,
Mark Borgerding, Erik de Castro Lopo, Mozilla, Amazon. Upstream: https://opus-codec.org/ (version 1.5.2,
`third_party/opus/VERSION.txt`). Used to encode and stream-decode Jukebox imported music tracks at 96 kbps VBR Ogg Opus.
Licence file: `third_party/opus/COPYING`, reproduced here.

```
Copyright 2001-2023 Xiph.Org, Skype Limited, Octasic,
                    Jean-Marc Valin, Timothy B. Terriberry,
                    CSIRO, Gregory Maxwell, Mark Borgerding,
                    Erik de Castro Lopo, Mozilla, Amazon

Redistribution and use in source and binary forms, with or without
modification, are permitted provided that the following conditions
are met:

- Redistributions of source code must retain the above copyright
notice, this list of conditions and the following disclaimer.

- Redistributions in binary form must reproduce the above copyright
notice, this list of conditions and the following disclaimer in the
documentation and/or other materials provided with the distribution.

- Neither the name of Internet Society, IETF or IETF Trust, nor the
names of specific contributors, may be used to endorse or promote
products derived from this software without specific prior written
permission.

THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
``AS IS'' AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER
OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR
PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF
LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING
NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.

Opus is subject to the royalty-free patent licenses which are
specified at:

Xiph.Org Foundation:
https://datatracker.ietf.org/ipr/1524/

Microsoft Corporation:
https://datatracker.ietf.org/ipr/1914/

Broadcom Corporation:
https://datatracker.ietf.org/ipr/1526/
```

### Zstandard / libzstd (BSD 3-Clause)

Copyright (c) Meta Platforms, Inc. and affiliates. All rights reserved. Upstream: https://github.com/facebook/zstd
(version 1.6.0, `third_party/zstd/VERSION.txt`). Used for lossless per-character deduplicated compression and fast
on-demand decompression of imported costume packs (`D4SPACK2`). Licence file: `third_party/zstd/LICENSE`, reproduced
here.

```
BSD License

For Zstandard software

Copyright (c) Meta Platforms, Inc. and affiliates. All rights reserved.

Redistribution and use in source and binary forms, with or without modification,
are permitted provided that the following conditions are met:

 * Redistributions of source code must retain the above copyright notice, this
   list of conditions and the following disclaimer.

 * Redistributions in binary form must reproduce the above copyright notice,
   this list of conditions and the following disclaimer in the documentation
   and/or other materials provided with the distribution.

 * Neither the name Facebook, nor Meta, nor the names of its contributors may
   be used to endorse or promote products derived from this software without
   specific prior written permission.

THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND
ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR
ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
(INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON
ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
(INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
```

### DOA2U recomp: Wi-Fi media streaming mode (MIT)

DOA2U recomp by Parker Allan, parkerallan/doa2u-recomp, MIT. Upstream: https://github.com/parkerallan/doa2u-recomp.
`src/net/np_transport.cpp` (`Transport::Impl::WifiOn` / `WifiOff`) is ported from `doa2u/src/nic/nic_net.c`
(`wlan_no_background_scans`, commit `361dccf`): media streaming mode on every connected Wi-Fi interface while the
transport runs, so Windows does not scan for other networks and hold outgoing frames. The DOA2U project states that its
code is MIT ("Project code is MIT", its README, section License) and ships no separate licence file; the MIT
permission notice is reproduced here with the author's name.

```
MIT License

Copyright (c) 2026 Parker Allan

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
```

### DOA2U import patch: the DOA2U costume runtime (used with its author's permission)

The DOA2U import patch for the community DOA4 recomp (its `README-DOA2U-IMPORT.txt`, dated 2026-11-04) by cambion0685
(Discord): the runtime that draws imported DOA2U costumes (body bending, chains, arm roll, accessory, effect and
material drawing). `src/doa2u_*.cpp` and `src/doa2u_*.h` are taken from it, each marked as third-party in its first
line, except `src/doa2u_shader_recipe.cpp` and `src/doa2u_shader_recipe.h`, which are DOA4 Online's own code; DOA4
Online changed the others to run on every platform it builds for and to load packages named by its costume library. The
patch's replacement shaders are not stored here: `src/doa2u_material_shaders.h` and `src/doa2u_shadow_shaders.h` hold
recipes that derive them at run time from the player's own DOA4 image (with `src/doa2u_shader_recipe.h`), and its
author's own changed bytes are the literal bytes in those two headers. Fix 3 is the exception: the literal bytes of the
kind 3 and kind 4 material shader recipes in `src/doa2u_material_shaders.h` also hold DOA4 Online's own changed bytes
(MIT), marked as ours at those recipes. The patch's edits to the game's generated code
are carried by `src/doa4_doa2u_hooks.cpp` (wrappers that make the same calls at the same function entries and exits)
and `src/doa4_doa2u_copies.cpp` (copies of seven generated functions whose lines ending `// doa2u` are the patch's
lines). The patch states no licence terms (its readme and `doa2u-import-patch.json` say nothing about them); its
author gave permission to use this code in DOA4 Online builds (2026-11-25), and it is used with that
permission, not under this repository's MIT licence.

### numpy (BSD 3-Clause)

Copyright (c) 2005-2023, NumPy Developers. Upstream: https://github.com/numpy/numpy, tag v1.26.3. The swimsuit
converter (it runs on the player's PC when the DOAX2 swimsuits are imported) must produce the same bits as the Python
script it was made from, so it ports numpy's float64 algorithms line by line, each function citing the numpy file and
line it follows: the default argsort (quicksort with its insertion-sort and heapsort fallbacks) and argmin in
`src/doa4_suitconv_sort.cpp` and `src/doa4_suitconv_sort.h`; the pairwise sum, the add reduction over a contiguous
axis, `mean`, `linspace` and the degrees-to-radians constant in `src/doa4_suitconv_num.cpp`. numpy's licence:

```
Copyright (c) 2005-2023, NumPy Developers.
All rights reserved.

Redistribution and use in source and binary forms, with or without
modification, are permitted provided that the following conditions are
met:

    * Redistributions of source code must retain the above copyright
       notice, this list of conditions and the following disclaimer.

    * Redistributions in binary form must reproduce the above
       copyright notice, this list of conditions and the following
       disclaimer in the documentation and/or other materials provided
       with the distribution.

    * Neither the name of the NumPy Developers nor the names of any
       contributors may be used to endorse or promote products derived
       from this software without specific prior written permission.

THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
"AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT
OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
(INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
```

### CPython (Python Software Foundation License 2.0)

Copyright (c) 2001 Python Software Foundation; All Rights Reserved. Upstream: https://github.com/python/cpython, tag
v3.12.1. The same converter follows CPython's float semantics line by line: `sum` over floats (`Python/bltinmodule.c`),
float floor division, `divmod` and `round`, the 2-byte and 4-byte float pack and unpack (`Objects/floatobject.c`),
`math.dist` (`Modules/mathmodule.c`) and the iteration order of a small `set` of ints (`Objects/setobject.c`). The
ports are in `src/doa4_suitconv_num.cpp`, `src/doa4_suitconv_cloth.cpp`, `src/doa4_suitconv_cloth.h`,
`src/doa4_suitconv_catx.cpp`, `src/doa4_suitconv_catx.h` and `src/doa4_suitconv_be.h`. Summary of the changes made to
Python's code, as the licence asks: the C functions were rewritten in C++ over plain arrays, with CPython's operation
order kept and its exceptions turned into a C++ error type. The licence (PSF License Agreement, Python Software
Foundation License Version 2):

```
PYTHON SOFTWARE FOUNDATION LICENSE VERSION 2

1. This LICENSE AGREEMENT is between the Python Software Foundation
("PSF"), and the Individual or Organization ("Licensee") accessing and
otherwise using this software ("Python") in source or binary form and
its associated documentation.

2. Subject to the terms and conditions of this License Agreement, PSF hereby
grants Licensee a nonexclusive, royalty-free, world-wide license to reproduce,
analyze, test, perform and/or display publicly, prepare derivative works,
distribute, and otherwise use Python alone or in any derivative version,
provided, however, that PSF's License Agreement and PSF's notice of copyright,
i.e., "Copyright (c) 2001 Python Software Foundation; All Rights Reserved"
are retained in Python alone or in any derivative version prepared by Licensee.

3. In the event Licensee prepares a derivative work that is based on
or incorporates Python or any part thereof, and wants to make
the derivative work available to others as provided herein, then
Licensee hereby agrees to include in any such work a brief summary of
the changes made to Python.

4. PSF is making Python available to Licensee on an "AS IS"
basis.  PSF MAKES NO REPRESENTATIONS OR WARRANTIES, EXPRESS OR
IMPLIED.  BY WAY OF EXAMPLE, BUT NOT LIMITATION, PSF MAKES NO AND
DISCLAIMS ANY REPRESENTATION OR WARRANTY OF MERCHANTABILITY OR FITNESS
FOR ANY PARTICULAR PURPOSE OR THAT THE USE OF PYTHON WILL NOT
INFRINGE ANY THIRD PARTY RIGHTS.

5. PSF SHALL NOT BE LIABLE TO LICENSEE OR ANY OTHER USERS OF PYTHON
FOR ANY INCIDENTAL, SPECIAL, OR CONSEQUENTIAL DAMAGES OR LOSS AS
A RESULT OF MODIFYING, DISTRIBUTING, OR OTHERWISE USING PYTHON,
OR ANY DERIVATIVE THEREOF, EVEN IF ADVISED OF THE POSSIBILITY THEREOF.

6. This License Agreement will automatically terminate upon a material
breach of its terms and conditions.

7. Nothing in this License Agreement shall be deemed to create any
relationship of agency, partnership, or joint venture between PSF and
Licensee.  This License Agreement does not grant permission to use PSF
trademarks or trade name in a trademark sense to endorse or promote
products or services of Licensee, or any third party.

8. By copying, installing or otherwise using Python, Licensee
agrees to be bound by the terms and conditions of this License Agreement.
```

### OpenBLAS (BSD 3-Clause): an acknowledgement, no code copied

The converter's matrix-vector and dot-product sums (`src/doa4_suitconv_cloth.cpp`, `Gemv3`, and
`src/doa4_suitconv_num.h`, `NpDotFused`) match the order of arithmetic of the OpenBLAS 0.3.23 kernels numpy 1.26.3 calls
(`dgemv_t_4.c` and the dot kernel), so that the results are the same bits. The arithmetic order was matched; no OpenBLAS
code was copied. OpenBLAS: https://github.com/OpenMathLib/OpenBLAS, Copyright (c) 2011-2014, The OpenBLAS Project, and
others, BSD 3-Clause.

### musl libc (MIT), the exp and atan2 functions

Copyright (c) 2005-2020 Rich Felker, et al. Upstream: https://musl.libc.org, tag v1.2.4. The swimsuit converter may not
call the C runtime's `exp` or `atan2` (their last bit differs between PCs), so `src/doa4_suitconv_num.cpp` carries
ports of musl's `src/math/exp.c` and `exp_data.c` (Copyright (c) 2018, Arm Limited, SPDX-License-Identifier: MIT) and
of `src/math/atan2.c` and `atan.c` (from FreeBSD's `e_atan2.c` and `s_atan.c`, Copyright (C) 1993 by Sun
Microsystems, Inc.). The licence text that file quotes, reproduced here:

```
musl as a whole is licensed under the following standard MIT license:

Copyright (c) 2005-2020 Rich Felker, et al.

Permission is hereby granted, free of charge, to any person obtaining
a copy of this software and associated documentation files (the
"Software"), to deal in the Software without restriction, including
without limitation the rights to use, copy, modify, merge, publish,
distribute, sublicense, and/or sell copies of the Software, and to
permit persons to whom the Software is furnished to do so, subject to
the following conditions:

The above copyright notice and this permission notice shall be
included in all copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,
EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.
IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY
CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT,
TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE
SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.

Copyright (c) 2018, Arm Limited.
SPDX-License-Identifier: MIT

Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
Developed at SunSoft, a Sun Microsystems, Inc. business.
Permission to use, copy, modify, and distribute this
software is freely granted, provided that this notice
is preserved.
```

### discord-rpc (MIT): the socket lookup, an acknowledgement, no file copied

Outside Windows, `src/doa4_discord.cpp` looks for Discord's IPC socket the way Discord's own discord-rpc does
(its `src/connection_unix.cpp`): the first of `$XDG_RUNTIME_DIR`, `$TMPDIR`, `$TMP`, `$TEMP` that is set, else `/tmp`,
and the names `discord-ipc-0` to `discord-ipc-9`. The lookup order was followed; no discord-rpc file was copied.
discord-rpc: https://github.com/discord/discord-rpc, Discord, Inc., MIT.

## Code the Linux build compiles from the SDK's `thirdparty/` folder

Only a build for Linux (or another system that is not Windows) compiles these; the Windows build does not.

### picosha2 (MIT)

Copyright (C) 2017 okdshin. Header-only SHA-256, compiled into the Linux build's updater (`src/doa4_updater.cpp`) from
the ReXGlue SDK's `thirdparty/picosha2/picosha2.h`. The licence text at the top of that header, reproduced here:

```
The MIT License (MIT)

Copyright (C) 2017 okdshin

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in
all copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
THE SOFTWARE.
```

### TinySHA1 (ISC)

Copyright (c) 2012-22 Saurav Mohapatra. Upstream: https://github.com/mohaps/TinySHA1 (the SDK's copy is the one
modified for Xenia). Header-only SHA-1 for the game-file check outside Windows (`src/doa4_gamefiles.cpp`), compiled from
the ReXGlue SDK's `thirdparty/crypto/TinySHA1.hpp`. The permission notice at the top of that header, reproduced here:

```
Copyright (c) 2012-22 SAURAV MOHAPATRA <mohaps@gmail.com>

Permission to use, copy, modify, and distribute this software for any
purpose with or without fee is hereby granted, provided that the above
copyright notice and this permission notice appear in all copies.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES
WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF
MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR
ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES
WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN
ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF
OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
```

## Libraries the build links

### SDL3 (zlib)

Simple DirectMedia Layer, Copyright (C) 1997-2026 Sam Lantinga. Every build links it through the ReXGlue SDK (sound
and controller input on Windows too). The Linux build's window, file dialogs and photo files
(`src/doa4_photo_posix.cpp`, `src/doa4_sdl_dialog.cpp`) use it through the ReXGlue SDK, whose `thirdparty/sdl3` it is
built from. Its licence (`thirdparty/sdl3/LICENSE.txt`), reproduced here:

```
Copyright (C) 1997-2026 Sam Lantinga <slouken@libsdl.org>

This software is provided 'as-is', without any express or implied
warranty.  In no event will the authors be held liable for any damages
arising from the use of this software.

Permission is granted to anyone to use this software for any purpose,
including commercial applications, and to alter it and redistribute it
freely, subject to the following restrictions:

1. The origin of this software must not be misrepresented; you must not
   claim that you wrote the original software. If you use this software
   in a product, an acknowledgment in the product documentation would be
   appreciated but is not required.
2. Altered source versions must be plainly marked as such, and must not be
   misrepresented as being the original software.
3. This notice may not be removed or altered from any source distribution.
```

## Downloaded on the first DOA2U import: the DOA2U importer (`DOA2U-importer-<id>.zip`, unpacked into `doa2u/`)

### DOA4 Character Editor v5 and its bundled parts (used with its author's permission)

The DOA2U costume import runs, on the player's PC, the conversion engine of the DOA4 Character Editor v5 by
cambion0685 (Discord), the author of the DOA2U import patch above. The DOA2U importer file is published as a separate
file on each release's page; the game downloads it on the first DOA2U import and unpacks it into `doa2u/` beside
`dead_or_alive_4.exe`. It carries the editor's `DOA4CharacterEditor.exe` and README.txt as `doa2u/engine/` (the README states no author and no licence terms) and its
`_internal/` folder as `doa2u/engine/_internal/`: the engine archive `engine.zip`, `worker.py`, `package.json`, the
data tables under `data/` and the native helpers under `native/`, with the private runtime listed below. The nine
template files the editor derives from a DOA4 copy are not shipped: the importer derives them on the player's PC from
the player's own DOA4 files, and `tools/game_bytes_check.py` checks every shipped file for game bytes before the
folder is staged. The editor states no licence terms; its author gave permission to use it in DOA4 Online builds
(2026-11-25), and it ships with that permission, not under this repository's MIT licence. `doa2u/importer/` is this
repository's own `tools/doa2u_importer` (MIT).

The parts under `doa2u/engine/_internal/`, with the licence each ships with:

- `native/doa4_costume_probe.exe`, `native/doa4_costume_probe_rev1.exe`, `native/doa4_resource_binding_probe.exe`,
  `native/doa4_resource_binding_probe_rev1.exe`: the editor author's own helpers (recompiled DOA4 code, for the
  original and the Rev 1 game image), under the permission above. No licence file shipped.
- `native/rexruntime.dll`, `native/rexgpu-xenos.dll`: by their names, builds of the ReXGlue SDK runtime
  (https://github.com/rexglue/rexglue-sdk) that the probes load. No licence file shipped; the SDK's licence (BSD
  3-Clause, its `LICENSE`):

  ```
  Copyright (c) 2026, Tom Clay <tomc@tctechstuff.com>

  Portions of this software are derived from the Xenia project:
  Copyright (c) 2022, Ben Vanik and Xenia project contributors
  https://xenia.jp

  All rights reserved.

  Redistribution and use in source and binary forms, with or without
  modification, are permitted provided that the following conditions are met:

  1. Redistributions of source code must retain the above copyright notice, this
     list of conditions and the following disclaimer.

  2. Redistributions in binary form must reproduce the above copyright notice,
     this list of conditions and the following disclaimer in the documentation
     and/or other materials provided with the distribution.

  3. Neither the name of the copyright holder nor the names of its
     contributors may be used to endorse or promote products derived from
     this software without specific prior written permission.

  THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
  AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
  IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
  DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE
  FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
  DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
  SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER
  CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY,
  OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
  OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
  ```
- `native/concrt140.dll`, `native/msvcp140.dll`, `native/msvcp140_1.dll`, `native/msvcp140_2.dll`,
  `native/vcruntime140.dll`, `native/vcruntime140_1.dll`, and `python/vcruntime140.dll`, `python/vcruntime140_1.dll`:
  the Microsoft Visual C++ runtime, redistributable files under Microsoft's terms for its Visual C++ redistributable
  package. No licence file shipped.
- `python/`: CPython 3.12.1 for Windows (`python.exe`, `python3.dll`, `python312.dll`, `python312.zip`, `DLLs/`,
  `Lib/`), Copyright (c) 2001 Python Software Foundation. Its licence ships as `python/LICENSE.txt`: the PSF License
  Version 2 quoted in the CPython entry above, Python's earlier licences, the conditions for the Microsoft
  Distributable Code in its Windows build, and the texts of bzip2, libffi and the Tcl/Tk-derived parts. That file
  has no text for three libraries the folder also carries: OpenSSL 3 (`DLLs/libcrypto-3.dll`, `DLLs/libssl-3.dll`;
  Apache License 2.0 upstream), SQLite (`DLLs/sqlite3.dll`; public domain upstream) and zlib (`DLLs/zlib1.dll`; the
  zlib licence upstream, the same terms as the SDL3 entry above).
- `python/Lib/site-packages/`, each with its own licence file shipped beside it:
  - numpy 1.26.3: `numpy-1.26.3.dist-info/LICENSE.txt`, the BSD 3-Clause text quoted in the numpy entry above,
    followed by the licences of the parts its Windows wheel carries (`numpy.libs/`: OpenBLAS, LAPACK and the GCC
    runtime library, the last under the GPL with the GCC Runtime Library Exception); also `numpy/ma/LICENSE` and
    `numpy/random/LICENSE.md`.
  - Pillow 10.2.0: `pillow-10.2.0.dist-info/LICENSE` (HPND: "Copyright © 1997-2011 by Secret Labs AB, Copyright ©
    1995-2011 by Fredrik Lundh, Copyright © 2010-2024 by Jeffrey A. Clark (Alex) and contributors").
  - networkx 3.2.1: `networkx-3.2.1.dist-info/LICENSE.txt` (BSD 3-Clause, "Copyright (C) 2004-2023, NetworkX
    Developers").
  - packaging 24.0: `packaging-24.0.dist-info/LICENSE`, `LICENSE.APACHE`, `LICENSE.BSD` (Apache License 2.0 or BSD
    2-Clause, at the user's choice).
  - unicorn 2.1.4 (`unicorn/`, with `unicorn/lib/unicorn.dll`): no licence file shipped. Its
    `unicorn-2.1.4.dist-info/METADATA` says "License: BSD License" and, in its description, "Distributed under free
    software license GPLv2" (the Unicorn engine, https://www.unicorn-engine.org, by Nguyen Anh Quynh and others).

## Downloaded for upscaled DOA2U stage textures: the upscaler (`DOA2U-upscaler-<id>.zip`, unpacked into `upscaler/`)

When the player chooses upscaled textures for the DOA2U stages, the game downloads this separate file from its release's
page and runs the program in it on the player's PC. The program and its model are unchanged files of the official
release v0.2.5.0 of Real-ESRGAN (https://github.com/xinntao/Real-ESRGAN/releases/tag/v0.2.5.0). Every licence text named
here ships word for word in `upscaler/licenses/` and is in this repository in `tools/doa2u_upscaler_licenses/`, whose
`README.txt` gives the exact source of each.

- The model `realesrgan-x4plus`: Real-ESRGAN, "Copyright (c) 2021, Xintao Wang", BSD 3-Clause (`Real-ESRGAN.txt`).
- The program `realesrgan-ncnn-vulkan`: Real-ESRGAN-ncnn-vulkan, "Copyright (c) 2021 Xintao Wang", based on
  realsr-ncnn-vulkan, "Copyright (c) 2019 nihui", MIT (`Real-ESRGAN-ncnn-vulkan.txt`).
- Built into the program:
  - ncnn, "Copyright (C) 2017 THL A29 Limited, a Tencent company", BSD 3-Clause, with the parts its text names
    (`ncnn.txt`).
  - glslang, by The Khronos Group and others: BSD 3-Clause and the other licences its text names (`glslang.txt`).
  - libwebp, "Copyright (c) 2010, Google Inc.", BSD 3-Clause (`libwebp.txt`), with its patent grant
    (`libwebp-patents.txt`).
  - stb_image and stb_image_write (the Linux program), "Copyright (c) 2017 Sean Barrett", MIT or public domain
    (`stb.txt`).
  - dirent (the Windows program), by Toni Ronkko, MIT (`dirent.txt`).
  - GCC's C++ library (the Linux program): GPL version 3 with the GCC Runtime Library Exception.
- `vcomp140.dll` (Windows): Microsoft's OpenMP runtime, which the program cannot start without; a redistributable file of
  Visual C++, passed on under Microsoft's terms for it. The debug version in the official archive (`vcomp140d.dll`) may
  not be passed on and is left out. The Windows program also has Microsoft's C and C++ runtime built in.

## Art in this repository

### Kenney "Input Prompts" (CC0)

Created and distributed by Kenney (https://kenney.nl/assets/input-prompts), licence: Creative Commons Zero (CC0,
http://creativecommons.org/publicdomain/zero/1.0/). The PlayStation, Nintendo Switch and Steam Deck button icons of the Esc menu's
Button prompts option: 28 of the pack's 128x128 "Double" PNGs, unmodified, in `assets/button_prompts/` with the pack's
`License.txt` (version 1.1a, taken from the copy vendored in https://github.com/NodotProject/nodot,
`addons/nodot/textures/kenney_inputs/`). `tools/make_button_prompt_icons.py` packs them into
`src/doa4_button_prompt_icons.inc`, which the game compiles in
(the coloured cross's purple is made DualShock 4 blue while packing; the PNGs themselves stay as Kenney made them). CC0 asks for nothing; Kenney is credited here and in the
README because the pack asks for it as a courtesy.

## Credits

The same names are in the README's Credits section.

- parkerallan (https://github.com/parkerallan): the original `doa4-recomp` (https://github.com/parkerallan/doa4-recomp)
  this repository is a fork of, and the DOA2U recompilation whose netplay layer (the lobby, join codes, hand-off
  files and connection layer) this port is ported from; GekkoNet and miniupnpc were copied from its `third_party/`
  folder (branch `netplay-release` of the DOA2U recompilation project).
- The ReXGlue SDK (https://github.com/rexglue/rexglue-sdk): the recompilation toolchain and runtime.
- Tekken 6 Native Online, by Ekspym and mahmoud-mess (https://github.com/Ekspym/tekken6-native-online-source,
  https://github.com/mahmoud-mess/tekken6-recomp): the audio and XMA lockstep of the SDK fork this port runs on is
  theirs, and their work is the main reference for the rollback-ready design.
- GekkoNet by HeatXD (https://github.com/HeatXD/GekkoNet), the input exchange, and miniupnpc by Thomas Bernard
  (https://github.com/miniupnp/miniupnp), the router port; their licences are above.
- MK-3D-rollback by Jstackzz (https://github.com/Jstackzz/MK-3D-rollback): studied for the lobby, rotation and
  hold-point design. No code taken.
- Also studied for the rollback research, no code taken: Project Slippi (https://github.com/project-slippi/Ishiiruka),
  Flycast (https://github.com/flyinghead/flycast), Xenia Canary netplay by AdrianCassar
  (https://github.com/AdrianCassar/xenia-canary), RMG-K (https://github.com/Jay-Day/RMG-K), 3SX
  (https://github.com/crowded-street/3sx) and Giuroll (https://github.com/Hagb/giuroll).
- Project Slippi (https://github.com/project-slippi/Ishiiruka) and Arte (https://github.com/JulienBernard3383279):
  0.3.7's pad read fix (one frame less input lag) was found by checking Slippi 3.7.0's "input suggestions" (Arte's
  "subframe rollback" idea) against this game. A different mechanism; no code taken.
- sheikproject (https://github.com/sheikproject): the DOAX2 swimsuit converter is built on their version of the
  original Blender script to import models into DOA4, found on the XeNTaX forums. That script could load a basic
  armature and the models; sheikproject heavily modified and updated it, and the converter's recipe follows their
  version. The original script's author is not known. The DOA2U stage converter's code for
  the Xbox 360's picture tiling comes from the same script.
- Kenney (https://kenney.nl): the PlayStation, Nintendo Switch and Steam Deck button icons ("Input Prompts", CC0; above).
- Thanks to everyone who helped playtest the online play.
- GGPO: no GGPO code is taken. GekkoNet is inspired by it and carries no GGPO code, so no GGPO notice is needed.
